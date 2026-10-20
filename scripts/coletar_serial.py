#!/usr/bin/env python3
"""Captura leituras REAIS do ESP32 para CSV Edge Impulse.
Exemplo: python coletar_serial.py --porta COM5 --classe livre --segundos 20
Requer: pip install pyserial
"""
import argparse
import csv
import json
import re
import time
from datetime import datetime, timezone
from pathlib import Path

LINE = re.compile(r"^\s*(\d+)\s*,\s*(\d+(?:\.\d+)?)\s*$")
CLASSES = ("livre", "obstaculo", "aproximando")


def parse_line(line):
    result = LINE.match(line)
    if not result:
        return None
    timestamp, value = result.groups()
    value = float(value)
    if not 0 <= value <= 200:
        return None
    return int(timestamp), value


def output_name(directory, label):
    number = 1
    while (directory / f"{label}.{number:03d}.csv").exists():
        number += 1
    return directory / f"{label}.{number:03d}.csv"


def save_data(path, readings):
    t0 = readings[0][0]
    with path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow(["timestamp", "dist_cm"])
        for ts, distance in readings:
            writer.writerow([ts - t0, f"{distance:.2f}"])


def main():
    parser = argparse.ArgumentParser(description="Dataset de distancia HC-SR04 a 10Hz")
    parser.add_argument("--porta", required=True, help="COM5 (Windows) ou /dev/ttyUSB0")
    parser.add_argument("--classe", choices=CLASSES, required=True)
    parser.add_argument("--segundos", type=float, default=20, help="tempo real de captura")
    parser.add_argument("--destino", type=Path, default=Path(__file__).resolve().parents[1]/"dataset"/"csv")
    args = parser.parse_args()
    if args.segundos < 2.5:
        parser.error("Grave pelo menos 2,5 segundos (minimo 20 amostras).")
    try:
        import serial
    except ImportError:
        parser.error("Dependencia ausente: execute 'python -m pip install pyserial'.")
    args.destino.mkdir(parents=True, exist_ok=True)
    saida = output_name(args.destino, args.classe)
    dados = []
    print("Conectando a", args.porta, "- aguarde o boot e posicione o objeto/sensor.")
    print("Classe:", args.classe, "| saida:", saida)
    with serial.Serial(args.porta, baudrate=115200, timeout=0.25) as porta:
        time.sleep(2.0)  # Algumas placas reiniciam ao abrir porta serial.
        porta.reset_input_buffer()
        inicio = time.monotonic()
        while time.monotonic() - inicio < args.segundos:
            linha = porta.readline().decode("utf-8", errors="ignore").strip()
            medida = parse_line(linha)
            if medida is None:
                continue
            if dados and medida[0] <= dados[-1][0]:
                continue
            dados.append(medida)
    if len(dados) < 20:
        raise SystemExit(f"Falha: somente {len(dados)} leituras. CSV nao foi criado. Confira TRIG/ECHO e porta.")
    deltas = [b[0]-a[0] for a,b in zip(dados,dados[1:])]
    gaps = [d for d in deltas if not 70 <= d <= 145]
    if gaps:
        print(f"ATENCAO: {len(gaps)} intervalos fora de 70..145 ms. Confira a serial antes do upload.")
    save_data(saida, dados)
    info = dict(arquivo=saida.name, classe=args.classe, sensor="HC-SR04", placa="ESP32", amostras=len(dados),
                inicio_utc=datetime.now(timezone.utc).isoformat(), amostragem_nominal_hz=10,
                duracao_s=round((dados[-1][0]-dados[0][0])/1000,2), intervalos_irregulares=len(gaps),
                origem="Medicoes adquiridas localmente via serial, nao simuladas")
    (saida.with_suffix('.metadata.json')).write_text(json.dumps(info, indent=2, ensure_ascii=False)+'\n', encoding='utf-8')
    print(f"Salvo: {saida} ({len(dados)} leituras, {info['duracao_s']} s)")
    print("Metadados de origem:",saida.with_suffix('.metadata.json'))

if __name__ == "__main__":
    main()
