from PIL import Image, ImageDraw, ImageFont
import io, os, sys, zipfile
sys.argv[1:] = [os.path.abspath(a) for a in sys.argv[1:]]; os.chdir(os.path.dirname(os.path.abspath(__file__)))
os.makedirs("sce_sys/livearea/contents", exist_ok=True); os.makedirs("ecras", exist_ok=True)
F = lambda s: ImageFont.truetype("C:/Windows/Fonts/arialbd.ttf", s)
APK = sys.argv[1] if len(sys.argv) > 1 else "base.apk"
z = zipfile.ZipFile(APK); icones = []
for n in z.namelist():
    if n.startswith("res/") and n.endswith(".png"):
        m = Image.open(io.BytesIO(z.read(n))).convert("RGBA")
        if m.width == m.height == 192: icones.append(m)
RED = max(icones, key=lambda m: len(m.getcolors(40000) or [0] * 40000))
def red(im, cx, cy, r, canto=True):
    t = RED.resize((r * 2, r * 2), Image.LANCZOS)
    if canto: k = Image.new("L", (r * 8, r * 8)); ImageDraw.Draw(k).rounded_rectangle((0, 0, r * 8 - 1, r * 8 - 1), r * 8 // 5, fill=255); t.putalpha(k.resize((r * 2, r * 2), Image.LANCZOS))
    im.paste(t, (cx - r, cy - r), t)
def fundo(w, h):
    im = Image.new("RGB", (w, h)); d = ImageDraw.Draw(im)
    for y in range(h): k = y / h; d.line((0, y, w, y), fill=(int(40 + 215 * k * .9), int(130 + 50 * k), int(210 - 130 * k)))
    return im
def texto(im, l, y):
    d = ImageDraw.Draw(im)
    for t, s, c in l: d.text(((im.width - d.textlength(t, font=F(s))) / 2, y), t, font=F(s), fill=c, stroke_width=max(1, s // 14), stroke_fill=(35, 22, 18)); y += int(s * 1.5)
def pal(im, p): im.quantize(128).save(p)
W, G = (255, 255, 255), (255, 235, 90)
i = fundo(128, 128); red(i, 64, 64, 64, False); pal(i, "sce_sys/icon0.png")
b = fundo(840, 500); red(b, 420, 175, 125); texto(b, [("Angry Birds Epic", 60, W), ("port para PS Vita", 24, G)], 335); pal(b, "sce_sys/livearea/contents/bg.png")
s = fundo(280, 158); red(s, 140, 58, 48); texto(s, [("Jogar", 28, W)], 113); pal(s, "sce_sys/livearea/contents/startup.png")
def msg(n, l): m = fundo(960, 544); red(m, 480, 130, 90); texto(m, l, 250); m.save("ecras/" + n)
X = ("Carrega em X para sair", 22, W)
msg("falta.png", [("Falta o ficheiro do jogo", 40, W), ("Copia o teu APK (All Stars 1.2.8.1) para:", 26, W), ("ux0:data/epic/base.apk", 32, G), X])
msg("invalido.png", [("Este APK não serve", 40, W), ("Usa o Angry Birds Epic All Stars 1.2.8.1", 28, G), X])
msg("plugin.png", [("Falta o plugin kubridge", 40, W), ("Põe kubridge.skprx (0.3.1) em ur0:tai e, no config.txt,", 24, W), ("por baixo de *KERNEL:  ur0:tai/kubridge.skprx", 28, G), ("Depois reinicia a consola", 24, W), X])
msg("espaco.png", [("Não consegui preparar os ficheiros", 38, W), ("Liberta uns 60 MB no cartão e tenta de novo", 28, G), X])
msg("preparar.png", [("A preparar o jogo", 40, W), ("Só acontece na primeira vez", 26, G)])
msg("carregar.png", [("A carregar", 40, W), ("Se a barra ficar vermelha, o erro ficou em ux0:data/epic/log.txt", 24, G)])
