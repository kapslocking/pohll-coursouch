import sys, glob, os
from PIL import Image, ImageOps
src = sys.argv[1]; out = sys.argv[2]; mode = sys.argv[3]
# angle = degrees clockwise to apply
rot = {i: 180 for i in range(631, 653)}
rot[628] = 0; rot[629] = 90; rot[630] = 90; rot[647] = 180
files = sorted(glob.glob(os.path.join(src, "photo_*_y.jpg")))
imgs = []
for f in files:
    n = int(os.path.basename(f).split("_")[1][-3:]) if False else int(os.path.basename(f).split("_")[1]) % 1000
    im = Image.open(f); print(n, im.size, im.getexif().get(274))
    im = ImageOps.exif_transpose(im).convert("RGB")
    a = rot[n] % 360
    if a: im = im.rotate(-a, expand=True)
    imgs.append((n, im))
if mode == "sheet":
    th = []
    for n, im in imgs:
        t = im.copy(); t.thumbnail((380, 380)); th.append(t)
    W = 6; cell = 400
    sheet = Image.new("RGB", (W*cell, 5*cell), "white")
    for i, t in enumerate(th):
        sheet.paste(t, ((i%W)*cell, (i//W)*cell))
    sheet.save(out)
if mode == "pdf":
    ims = [im for _, im in imgs]
    ims[0].save(out, "PDF", save_all=True, append_images=ims[1:], resolution=100.0, quality=90)
    print("pages", len(ims))
