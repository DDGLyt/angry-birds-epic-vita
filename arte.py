from PIL import Image, ImageDraw, ImageFont
import io, os, sys, zipfile
sys.argv[1:] = [os.path.abspath(a) for a in sys.argv[1:]]; os.chdir(os.path.dirname(os.path.abspath(__file__)))
os.makedirs("sce_sys/livearea/contents", exist_ok=True); os.makedirs("ecras", exist_ok=True)
F = lambda s: ImageFont.truetype("C:/Windows/Fonts/arialbd.ttf", s)
def emblema():
    im = Image.new("RGBA", (1024, 1024)); d = ImageDraw.Draw(im)
    for y in range(1024): k = y / 1023; d.line((0, y, 1023, y), fill=(int(28 + 20 * k), int(92 + 60 * k), int(150 + 50 * k), 255))
    for s_ in (1, -1):
        e = Image.new("RGBA", im.size); q = ImageDraw.Draw(e)
        q.polygon([(512, 20), (562, 100), (562, 700), (462, 700), (462, 100)], fill=(38, 30, 34)); q.polygon([(512, 48), (546, 108), (546, 690), (478, 690), (478, 108)], fill=(226, 234, 240)); q.polygon([(512, 48), (512, 690), (478, 690), (478, 108)], fill=(176, 190, 202))
        q.rounded_rectangle((372, 680, 652, 752), 30, fill=(240, 178, 50), outline=(38, 30, 34), width=16); q.rounded_rectangle((474, 740, 550, 930), 24, fill=(122, 74, 44), outline=(38, 30, 34), width=16); q.ellipse((456, 900, 568, 1012), fill=(240, 178, 50), outline=(38, 30, 34), width=16)
        im.alpha_composite(e.rotate(45 * s_, Image.BICUBIC))
    def esc(m, c):
        p = [(512 - 300 + m, 230 + m), (512, 180 + m), (512 + 300 - m, 230 + m)]
        for i in range(41): t = i / 40; p.append((512 + (300 - m) * (1 - t ** 2.6), 230 + m + (650 - 2 * m) * (.35 + .65 * t)))
        for i in range(41): t = 1 - i / 40; p.append((512 - (300 - m) * (1 - t ** 2.6), 230 + m + (650 - 2 * m) * (.35 + .65 * t)))
        d.polygon(p, fill=c)
    esc(0, (38, 30, 34)); esc(20, (240, 178, 50)); esc(62, (38, 30, 34)); esc(76, (198, 44, 40))
    f = F(430); w = d.textlength("E", font=f); d.text((512 - w / 2, 262), "E", font=f, fill=(255, 246, 224), stroke_width=16, stroke_fill=(38, 30, 34))
    return im
def do_apk(p):
    z = zipfile.ZipFile(p); v = []
    for n in z.namelist():
        if n.startswith("res/") and n.endswith(".png"):
            m = Image.open(io.BytesIO(z.read(n))).convert("RGBA")
            if m.width == m.height == 192: v.append(m)
    return max(v, key=lambda m: len(m.getcolors(40000) or [0] * 40000))
RED = do_apk(sys.argv[1]) if len(sys.argv) > 1 else emblema()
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
b = fundo(840, 500); red(b, 420, 175, 125); texto(b, [("Angry Birds Epic", 60, W), ("PS Vita port", 24, G)], 335); pal(b, "sce_sys/livearea/contents/bg.png")
s = fundo(280, 158); red(s, 140, 58, 48); texto(s, [("Play", 28, W)], 113); pal(s, "sce_sys/livearea/contents/startup.png")
def msg(n, l): m = fundo(960, 544); red(m, 480, 130, 90); texto(m, l, 250); m.save("ecras/" + n)
X = ("Press X to exit", 22, W)
msg("falta.png", [("Game file missing", 40, W), ("Copy your APK (All Stars 1.2.8.1) to:", 26, W), ("ux0:data/epic/base.apk", 32, G), X])
msg("invalido.png", [("This APK is not supported", 40, W), ("Use Angry Birds Epic All Stars 1.2.8.1", 28, G), X])
msg("plugin.png", [("kubridge plugin missing", 40, W), ("Put kubridge.skprx (0.3.1) in ur0:tai and, in config.txt,", 24, W), ("under *KERNEL add:  ur0:tai/kubridge.skprx", 28, G), ("Then reboot the console", 24, W), X])
msg("espaco.png", [("Could not prepare the files", 38, W), ("Free up about 60 MB on the card and try again", 28, G), X])
msg("preparar.png", [("Preparing the game", 40, W), ("This only happens the first time", 26, G)])
msg("carregar.png", [("Loading", 40, W), ("If the bar turns red, check ux0:data/epic/log.txt", 24, G)])
