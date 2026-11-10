from PIL import Image, ImageDraw, ImageFont
S = 2  # supersample
W, H = 1700, 1180
img = Image.new("RGB", (W*S, H*S), "white")
d = ImageDraw.Draw(img)
F = "C:/Windows/Fonts/"
def font(name, size): return ImageFont.truetype(F+name, size*S)
fb = font("arialbd.ttf", 22); fm = font("consola.ttf", 17); fi = font("consolai.ttf", 17); fs = font("ariali.ttf", 16)
HEAD = (242, 244, 246); LINE = (30, 30, 30)

def box(x, y, w, name, fields, methods, note=None):
    lh = 24
    hh = 40 + (22 if note else 0)
    fh = len(fields)*lh + 12
    mh = len(methods)*lh + 12
    h = hh + fh + mh
    d.rectangle([x*S, y*S, (x+w)*S, (y+h)*S], fill="white", outline=LINE, width=2*S)
    d.rectangle([x*S, y*S, (x+w)*S, (y+hh)*S], fill=HEAD, outline=LINE, width=2*S)
    tw = d.textlength(name, font=fb)/S
    d.text(((x+(w-tw)/2)*S, (y+8)*S), name, font=fb, fill="black")
    if note:
        nw = d.textlength(note, font=fs)/S
        d.text(((x+(w-nw)/2)*S, (y+36)*S), note, font=fs, fill=(60,60,60))
    d.line([x*S, (y+hh+fh)*S, (x+w)*S, (y+hh+fh)*S], fill=LINE, width=2*S)
    for i, t in enumerate(fields):
        d.text(((x+10)*S, (y+hh+6+i*lh)*S), t, font=fm, fill="black")
    for i, t in enumerate(methods):
        d.text(((x+10)*S, (y+hh+fh+6+i*lh)*S), t, font=fm, fill="black")
    return (x, y, w, h)

def arrow_to_parent(child, parent, mid=None):
    cx = child[0] + child[2]/2; cy = child[1]
    px = parent[0] + parent[2]/2; py = parent[1] + parent[3]
    my = mid if mid else (cy + py)/2
    pts = [(cx, cy), (cx, my), (px, my), (px, py + 22)]
    # line
    d.line([(x*S, y*S) for x, y in pts], fill=LINE, width=2*S)
    # hollow triangle at parent
    tri = [(px*S, py*S), ((px-12)*S, (py+22)*S), ((px+12)*S, (py+22)*S)]
    d.polygon(tri, fill="white", outline=LINE)
    d.line(tri+[tri[0]], fill=LINE, width=2*S)

veh = box(560, 20, 580, "Vehicle", [
    "- brand: String", "- year: int", "- created: static int", "- destroyed: static int"], [
    "+ Vehicle(), Vehicle(brand, year)", "+ virtual ~Vehicle()",
    "+ getBrand(), setBrand(), getYear(), setYear()",
    "+ virtual typeName(), loadText(),", "          seatsText(), featureText()",
    "+ virtual print(), read()", "+ virtual fieldCount(), fieldName(),", "          editField()",
    "+ static printHeader(), printTable()", "+ printRow(), getCreated(), getDestroyed()"],
    note="базовый класс")
cargo = box(60, 530, 560, "CargoVehicle", ["- loadCapacity: double"], [
    "+ getLoadCapacity(), setLoadCapacity()", "+ typeName(), loadText() override",
    "+ print(), read() override", "+ fieldCount(), fieldName(),", "   editField() override"])
pas = box(1000, 530, 600, "PassengerVehicle", ["- seats: int"], [
    "+ getSeats(), setSeats()", "+ typeName(), seatsText() override",
    "+ print(), read() override", "+ fieldCount(), fieldName(),", "   editField() override"])
dump = box(60, 890, 560, "DumpTruck", ["- bodyVolume: double"], [
    "+ getBodyVolume(), setBodyVolume()", "+ typeName(), featureText() override",
    "+ print(), read() override", "+ fieldCount(), fieldName(), editField()"])
bus = box(700, 890, 440, "Bus", ["- fuelType: String"], [
    "+ getFuelType(), setFuelType()", "+ typeName(), featureText() override", "+ print(), read() override", "+ fieldCount(), fieldName(),", "   editField() override"])
tro = box(1180, 890, 440, "Trolleybus", ["- voltage: int"], [
    "+ getVoltage(), setVoltage()", "+ typeName(), featureText() override", "+ print(), read() override", "+ fieldCount(), fieldName(),", "   editField() override"])
arrow_to_parent(cargo, veh, 492)
arrow_to_parent(pas, veh, 492)
arrow_to_parent(dump, cargo, 840)
arrow_to_parent(bus, pas, 840)
arrow_to_parent(tro, pas, 840)
img = img.resize((W, H), Image.LANCZOS)
# crop empty bottom
bbox = Image.eval(img.convert("L"), lambda p: 255-p).getbbox()
img = img.crop((0, 0, W, bbox[3]+20))
img.save("class_diagram3.png", dpi=(200, 200)); print(img.size)
