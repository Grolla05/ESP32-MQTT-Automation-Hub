#!/usr/bin/env python3
"""Gera docs/prints/dashboard.png: ilustração do dashboard Node-RED (dashboard/flows.json).
Não é print real; reproduz o layout dos grupos Status, Sensores e Atuadores.
Uso: python tools/dashboard_mock.py [-o docs/prints/dashboard.png]"""
import argparse
import math
from PIL import Image, ImageDraw, ImageFont

def fonte(t, bold=False):
    for n in (("arialbd.ttf" if bold else "arial.ttf"), ("DejaVuSans-Bold.ttf" if bold else "DejaVuSans.ttf")):
        try:
            return ImageFont.truetype(n, t)
        except OSError:
            pass
    return ImageFont.load_default()

AZUL, FUNDO, CARD, TXT, CINZA = (9, 113, 191), (238, 238, 238), (255, 255, 255), (40, 40, 40), (190, 190, 190)
VERDE, AMAR, VERM = (0, 181, 0), (230, 230, 0), (202, 56, 56)

def gauge(d, cx, cy, r, valor, titulo):
    d.text((cx, cy - r - 24), titulo, font=fonte(18), fill=TXT, anchor="mm")
    caixa = (cx - r, cy - r, cx + r, cy + r)
    d.arc(caixa, 180, 360, fill=CINZA, width=26)
    cor = VERDE if valor < 50 else AMAR if valor < 80 else VERM
    d.arc(caixa, 180, 180 + int(180 * valor / 100), fill=cor, width=26)
    d.text((cx, cy - 18), f"{valor}", font=fonte(34, True), fill=TXT, anchor="mm")
    d.text((cx, cy + 14), "%", font=fonte(16), fill=TXT, anchor="mm")

def card(d, x, y, w, h, titulo):
    d.rectangle((x, y, x + w, y + h), fill=CARD, outline=(220, 220, 220))
    d.text((x + 16, y + 14), titulo, font=fonte(20, True), fill=TXT)

def linha(d, x, y, w, rot, valor, cor=TXT):
    d.text((x + 16, y), rot, font=fonte(18), fill=TXT)
    d.text((x + w - 16, y), valor, font=fonte(18, True), fill=cor, anchor="ra")

def chave(d, x, y, w, rot, ligado):
    d.text((x + 16, y), rot, font=fonte(18), fill=TXT)
    bx = x + w - 76
    d.rounded_rectangle((bx, y + 2, bx + 52, y + 24), 11, fill=AZUL if ligado else CINZA)
    cx = bx + (40 if ligado else 12)
    d.ellipse((cx - 13, y - 1, cx + 13, y + 27), fill=(250, 250, 250), outline=(160, 160, 160))

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-o", default="docs/prints/dashboard.png")
    a = ap.parse_args()
    W, H = 1200, 720
    im = Image.new("RGB", (W, H), FUNDO)
    d = ImageDraw.Draw(im)
    d.rectangle((0, 0, W, 60), fill=AZUL)
    d.text((24, 30), "Casa  ·  Central MQTT ESP32", font=fonte(24, True), fill="white", anchor="lm")
    d.text((W - 24, 30), "ilustração do dashboard/flows.json", font=fonte(15), fill="white", anchor="rm")

    card(d, 24, 84, 360, 130, "Status")
    linha(d, 24, 134, 360, "ESP32 (LWT)", "online", VERDE)
    linha(d, 24, 170, 360, "Tópico", "casa/esp32/status")

    card(d, 24, 238, 360, 450, "Sensores")
    gauge(d, 204, 410, 100, 62, "Luminosidade (LDR)")
    linha(d, 24, 466, 360, "Potenciômetro", "35 %")
    linha(d, 24, 506, 360, "Botão 1", "solto")
    linha(d, 24, 546, 360, "Botão 2", "apertado", AZUL)
    d.text((40, 620), "Publica só em mudança (banda morta 2 %).", font=fonte(15), fill=(110, 110, 110))

    card(d, 408, 84, 380, 604, "Atuadores")
    d.text((424, 140), "LED (%)", font=fonte(18), fill=TXT)
    d.line((440, 190, 760, 190), fill=CINZA, width=6)
    d.line((440, 190, 440 + int(320 * 0.4), 190), fill=AZUL, width=6)
    d.ellipse((440 + 128 - 11, 179, 440 + 128 + 11, 201), fill=AZUL)
    d.text((440 + 128, 216), "40", font=fonte(16, True), fill=TXT, anchor="mm")
    chave(d, 408, 260, 380, "Relé (transistor)", True)
    chave(d, 408, 316, 380, "Buzzer", False)
    d.rounded_rectangle((440, 380, 756, 428), 6, fill=AZUL)
    d.text((598, 404), "BIP CURTO", font=fonte(18, True), fill="white", anchor="mm")
    d.text((424, 470), "Estado vem de casa/esp32/<atuador>/state", font=fonte(15), fill=(110, 110, 110))
    d.text((424, 494), "(retained); widgets com passthru = false.", font=fonte(15), fill=(110, 110, 110))

    card(d, 812, 84, 364, 300, "Automação")
    d.text((828, 140), "btn1 = 1  →  cmd/rele = TOGGLE", font=fonte(17), fill=TXT)
    d.text((828, 176), "A regra mora no Node-RED,", font=fonte(15), fill=(110, 110, 110))
    d.text((828, 198), "não no firmware.", font=fonte(15), fill=(110, 110, 110))
    im.save(a.o)
    print("PNG:", a.o)

if __name__ == "__main__":
    main()
