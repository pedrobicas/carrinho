#!/usr/bin/env python3
"""Valida as leituras REAIS e quantidade das classes para o Edge Impulse; nao gera dados."""
import argparse
import csv
from collections import defaultdict
from pathlib import Path


def analyze(folder):
    stats = defaultdict(lambda: [0, 0, 0])  # arquivos, amostras, avisos
    files = sorted(folder.glob('*.csv'))
    if not files:
        print('Nenhum CSV presente. Colete os dados com coletar_serial.py.')
        return False
    valid = True
    for file in files:
        label = file.name.split('.')[0]
        if label not in ('livre', 'obstaculo', 'aproximando'):
            print('ERRO', file.name, ': classe desconhecida')
            valid = False; continue
        try:
            with file.open(newline='', encoding='utf-8-sig') as f:
                rows = list(csv.DictReader(f))
        except (OSError, csv.Error) as exc:
            print('ERRO',file.name,exc)
            valid = False; continue
        if not rows or set(rows[0]) != {'timestamp','dist_cm'}:
            print('ERRO', file.name, ': colunas devem ser timestamp,dist_cm')
            valid = False;continue
        problems = []
        ts = []
        for r in rows:
            try:
                t=float(r['timestamp']); d=float(r['dist_cm'])
                if not 0 <= d <= 200: problems.append('dist fora de 0..200')
                ts.append(t)
            except (ValueError,TypeError): problems.append('valor nao numerico')
        if len(rows) < 20: problems.append('menos de 20 leituras')
        bad_gaps = sum(not (70 <= b-a <= 145) for a,b in zip(ts, ts[1:]))
        if bad_gaps: problems.append(f'{bad_gaps} intervalos fora de 70..145ms')
        stats[label][0] += 1
        stats[label][1] += len(rows)
        stats[label][2] += len(problems)
        if problems:
            valid = False
            print('AVISO', file.name, '|', ', '.join(problems))
        else:
            print('OK',file.name, f'{len(rows)} leituras')
    print('\nResumo:')
    for label in ('livre','aproximando','obstaculo'):
        count, samples, issues = stats[label]
        print(f'  {label:12} {count:3} arquivos, {samples:4} leituras, {issues} alertas')
        if count == 0:valid=False
    print('TOTAL:', sum(x[0] for x in stats.values()), 'arquivos,',sum(x[1] for x in stats.values()),'leituras')
    return valid

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('pasta', nargs='?', type=Path,default=Path(__file__).resolve().parents[1]/'dataset/csv')
    a=p.parse_args()
    exit(0 if analyze(a.pasta) else 1)
