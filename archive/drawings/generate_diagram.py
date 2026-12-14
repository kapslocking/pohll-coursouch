from PIL import Image, ImageDraw, ImageFont
import math

# Supersampling factor for crisp anti-aliased rendering
S = 2
W = 2800
H = 1850

img = Image.new("RGB", (W * S, H * S), "white")
draw = ImageDraw.Draw(img)

# Try loading fonts
font_path_regular = "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf"
font_path_bold = "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf"
font_path_italic = "/usr/share/fonts/truetype/liberation/LiberationSans-Italic.ttf"
font_path_mono = "/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf"

def get_font(path, size):
    try:
        return ImageFont.truetype(path, size * S)
    except:
        return ImageFont.load_default()

f_title = get_font(font_path_bold, 18)
f_stereo = get_font(font_path_italic, 13)
f_member = get_font(font_path_regular, 13)
f_member_bold = get_font(font_path_bold, 13)
f_note = get_font(font_path_italic, 12)

COLOR_LINE = (40, 40, 40)
COLOR_HEADER_BG = (245, 247, 250)
COLOR_TEXT = (20, 20, 20)

def draw_class(x, y, w, name, attrs, methods, stereo=None, is_abstract=False):
    lh = 19
    hh = 34 + (18 if stereo else 0)
    ah = len(attrs) * lh + (10 if attrs else 6)
    mh = len(methods) * lh + (10 if methods else 6)
    h = hh + ah + mh

    # Box outline
    draw.rectangle([x * S, y * S, (x + w) * S, (y + h) * S], fill="white", outline=COLOR_LINE, width=2 * S)
    # Header background
    draw.rectangle([x * S, y * S, (x + w) * S, (y + hh) * S], fill=COLOR_HEADER_BG, outline=COLOR_LINE, width=2 * S)

    # Header text
    curr_y = y + 6
    if stereo:
        tw = draw.textlength(stereo, font=f_stereo) / S
        draw.text(((x + (w - tw) / 2) * S, curr_y * S), stereo, font=f_stereo, fill=(80, 80, 80))
        curr_y += 18
    
    tw = draw.textlength(name, font=f_title) / S
    draw.text(((x + (w - tw) / 2) * S, curr_y * S), name, font=f_title, fill=COLOR_TEXT)

    # Divider between header and attrs
    draw.line([x * S, (y + hh) * S, (x + w) * S, (y + hh) * S], fill=COLOR_LINE, width=2 * S)

    # Attrs
    curr_y = y + hh + 6
    for a in attrs:
        draw.text(((x + 10) * S, curr_y * S), a, font=f_member, fill=COLOR_TEXT)
        curr_y += lh

    # Divider between attrs and methods
    draw.line([x * S, (y + hh + ah) * S, (x + w) * S, (y + hh + ah) * S], fill=COLOR_LINE, width=2 * S)

    # Methods
    curr_y = y + hh + ah + 6
    for m in methods:
        f = f_member_bold if (is_abstract and "= 0" in m) else f_member
        draw.text(((x + 10) * S, curr_y * S), m, font=f, fill=COLOR_TEXT)
        curr_y += lh

    return (x, y, w, h)

def draw_arrow(child_box, parent_box, style="inheritance", mid_y=None, side="top-bottom"):
    # Calculate connection points
    if side == "top-bottom":
        cx = child_box[0] + child_box[2] / 2
        cy = child_box[1]
        px = parent_box[0] + parent_box[2] / 2
        py = parent_box[1] + parent_box[3]
        my = mid_y if mid_y is not None else (cy + py) / 2
        pts = [(cx, cy), (cx, my), (px, my), (px, py + (16 if style=="inheritance" else 0))]
    elif side == "left-right":
        cx = child_box[0] + child_box[2]
        cy = child_box[1] + child_box[3] / 2
        px = parent_box[0]
        py = parent_box[1] + parent_box[3] / 2
        mx = (cx + px) / 2
        pts = [(cx, cy), (mx, cy), (mx, py), (px - (16 if style=="inheritance" else 0), py)]
    elif side == "right-left":
        cx = child_box[0]
        cy = child_box[1] + child_box[3] / 2
        px = parent_box[0] + parent_box[2]
        py = parent_box[1] + parent_box[3] / 2
        mx = (cx + px) / 2
        pts = [(cx, cy), (mx, cy), (mx, py), (px + (16 if style=="inheritance" else 0), py)]

    # Draw lines
    for i in range(len(pts) - 1):
        draw.line([pts[i][0] * S, pts[i][1] * S, pts[i+1][0] * S, pts[i+1][1] * S], fill=COLOR_LINE, width=2 * S)

    # Draw arrow head
    if style == "inheritance":
        last = pts[-1]
        if side == "top-bottom":
            tri = [(px * S, py * S), ((px - 8) * S, (py + 16) * S), ((px + 8) * S, (py + 16) * S)]
        elif side == "left-right":
            tri = [(px * S, py * S), ((px - 16) * S, (py - 8) * S), ((px - 16) * S, (py + 8) * S)]
        elif side == "right-left":
            tri = [(px * S, py * S), ((px + 16) * S, (py - 8) * S), ((px + 16) * S, (py + 8) * S)]
        draw.polygon(tri, fill="white", outline=COLOR_LINE)
        draw.line(tri + [tri[0]], fill=COLOR_LINE, width=2 * S)
    elif style == "composition":
        # diamond at child
        first = pts[0]
        d_len = 10
        if side == "top-bottom":
            poly = [(cx * S, cy * S), ((cx - 6) * S, (cy - d_len) * S), (cx * S, (cy - 2 * d_len) * S), ((cx + 6) * S, (cy - d_len) * S)]
        elif side == "left-right":
            poly = [(cx * S, cy * S), ((cx + d_len) * S, (cy - 6) * S), ((cx + 2 * d_len) * S, cy * S), ((cx + d_len) * S, (cy + 6) * S)]
        draw.polygon(poly, fill=COLOR_LINE, outline=COLOR_LINE)

# ----------------- DRAW BOXES -----------------

# 1. Date
b_date = draw_class(40, 40, 260, "Date", [
    "+ day: int", "+ month: int", "+ year: int"
], [
    "+ Date()", "+ Date(d, m, y)", "+ isValid(): bool",
    "+ toString(): string", "+ toDays(): int",
    "+ fromString(s): Date", "+ today(): Date"
], stereo="«struct»")

# 2. Deque<T>
b_deque = draw_class(340, 40, 360, "Deque<T>", [
    "- head: Node*", "- tail: Node*", "- size_: int"
], [
    "+ Deque()", "+ ~Deque()",
    "+ push_back(val: const T&): void",
    "+ push_front(val: const T&): void",
    "+ pop_back(): void", "+ pop_front(): void",
    "+ operator[](idx: int): T&",
    "+ size(): int", "+ empty(): bool",
    "+ sort(comp: Comparator): void",
    "+ clear(): void"
], stereo="«template container»")

# 3. Base Season
b_season = draw_class(40, 420, 340, "Season", [
    "+ year: int", "+ games: int",
    "+ penaltyMinutes: int"
], [
    "+ Season(yr, g, pm)", "+ virtual ~Season()",
    "+ virtual clone(): Season* = 0",
    "+ virtual rating(): double = 0",
    "+ virtual toString(): string = 0"
], stereo="«abstract»", is_abstract=True)

# 3a. GoalieSeason
b_gseason = draw_class(40, 720, 310, "GoalieSeason", [
    "+ minutes: int", "+ shots: int",
    "+ goalsAgainst: int", "+ shutouts: int"
], [
    "+ gaa(): double", "+ savePercent(): double",
    "+ rating(): double override",
    "+ clone(): Season* override",
    "+ toString(): string override",
    "+ fromString(s): GoalieSeason*"
])

# 3b. DefenderSeason
b_dseason = draw_class(370, 720, 320, "DefenderSeason", [
    "+ goals: int", "+ assists: int",
    "+ plusMinus: int", "+ blockedShots: int"
], [
    "+ points(): int", "+ pointsPerGame(): double",
    "+ rating(): double override",
    "+ clone(): Season* override",
    "+ toString(): string override",
    "+ fromString(s): DefenderSeason*"
])

# 3c. ForwardSeason
b_fseason = draw_class(710, 720, 330, "ForwardSeason", [
    "+ goals: int", "+ assists: int",
    "+ plusMinus: int", "+ shotsOnGoal: int",
    "+ gameWinningGoals: int",
    "+ faceoffsWon: int", "+ faceoffsTotal: int"
], [
    "+ points(): int", "+ pointsPerGame(): double",
    "+ faceoffWinPercent(): double",
    "+ rating(): double override",
    "+ clone(): Season* override",
    "+ toString(): string override",
    "+ fromString(s): ForwardSeason*"
])

# 4. Player (Level 1)
b_player = draw_class(1080, 40, 480, "Player", [
    "+ number: int", "+ surname: string", "+ name: string",
    "+ birthDate: Date", "+ position: Position",
    "+ height: int", "+ weight: int",
    "+ hand: Hand", "+ status: Status", "+ active: bool",
    "+ contractStart: Date", "+ contractEnd: Date",
    "+ games: int", "+ penaltyMinutes: int",
    "# seasons: Deque<Season*>"
], [
    "+ Player(...)", "+ virtual ~Player()",
    "+ virtual clone(): Player* = 0",
    "+ virtual rating(): double = 0",
    "+ virtual seasonRating(idx: int): double = 0",
    "+ virtual dynamicsText(s1, s2): string = 0",
    "+ age(): int", "+ daysToContractEnd(): int",
    "+ addSeason(s: Season*): void",
    "+ seasonsCount(): int", "+ tableRow(): string",
    "+ fromString(line: string): Player*"
], stereo="«abstract»", is_abstract=True)

# 5. Team
b_team = draw_class(1620, 40, 440, "Team", [
    "- players: Player*[MAX_PLAYERS]",
    "- count: int"
], [
    "+ Team()", "+ ~Team()",
    "+ add(p: Player*): void",
    "+ removeByNumber(num: int): void",
    "+ getByNumber(num: int): Player*",
    "+ size(): int", "+ operator[](i): Player&",
    "+ find(): Team", "+ sort(): Team",
    "+ suggestReplacement(num: int): void",
    "+ print(out: ostream&): void",
    "+ loadFromFile(dir: string): void",
    "+ saveToFile(dir: string): void"
], stereo="«container»")

# 6. Goalie (Level 2A)
b_goalie = draw_class(1080, 680, 360, "Goalie", [
    "+ minutes: int", "+ shots: int",
    "+ goalsAgainst: int", "+ shutouts: int"
], [
    "+ Goalie(...)", "+ clone(): Player* override",
    "+ gaa(): double", "+ savePercent(): double",
    "+ rating(): double override",
    "+ seasonRating(idx): double override",
    "+ dynamicsText(s1, s2): string override"
])

# 7. FieldPlayer (Level 2B)
b_field = draw_class(1480, 680, 360, "FieldPlayer", [
    "+ goals: int", "+ assists: int", "+ plusMinus: int"
], [
    "+ FieldPlayer(...)", "+ points(): int",
    "+ pointsPerGame(): double"
], stereo="«abstract»", is_abstract=True)

# 8. Defender (Level 3A)
b_def = draw_class(1300, 960, 330, "Defender", [
    "+ blockedShots: int"
], [
    "+ Defender(...)", "+ rating(): double override",
    "+ seasonRating(idx): double override",
    "+ dynamicsText(s1, s2): string override"
], stereo="«abstract»", is_abstract=True)

# 9. Forward (Level 3B)
b_fwd = draw_class(1680, 960, 350, "Forward", [
    "+ shotsOnGoal: int", "+ gameWinningGoals: int"
], [
    "+ Forward(...)", "+ rating(): double override",
    "+ seasonRating(idx): double override",
    "+ dynamicsText(s1, s2): string override"
], stereo="«abstract»", is_abstract=True)

# 10. Concrete Positions (Level 4)
b_ldef = draw_class(1140, 1260, 240, "LeftDefender", [], [
    "+ LeftDefender(...)", "+ clone(): Player* override"
])
b_rdef = draw_class(1400, 1260, 240, "RightDefender", [], [
    "+ RightDefender(...)", "+ clone(): Player* override"
])
b_cfor = draw_class(1660, 1260, 290, "CenterForward", [
    "+ faceoffsWon: int", "+ faceoffsTotal: int"
], [
    "+ CenterForward(...)", "+ clone(): Player* override",
    "+ faceoffWinPercent(): double",
    "+ rating(): double override"
])
b_lfor = draw_class(1970, 1260, 240, "LeftForward", [], [
    "+ LeftForward(...)", "+ clone(): Player* override"
])
b_rfor = draw_class(2230, 1260, 240, "RightForward", [], [
    "+ RightForward(...)", "+ clone(): Player* override"
])

# ----------------- DRAW CONNECTIONS -----------------

# Season hierarchy
draw_arrow(b_gseason, b_season, mid_y=680)
draw_arrow(b_dseason, b_season, mid_y=680)
draw_arrow(b_fseason, b_season, mid_y=680)

# Player hierarchy
draw_arrow(b_goalie, b_player, mid_y=640)
draw_arrow(b_field, b_player, mid_y=640)

draw_arrow(b_def, b_field, mid_y=920)
draw_arrow(b_fwd, b_field, mid_y=920)

draw_arrow(b_ldef, b_def, mid_y=1220)
draw_arrow(b_rdef, b_def, mid_y=1220)
draw_arrow(b_cfor, b_fwd, mid_y=1220)
draw_arrow(b_lfor, b_fwd, mid_y=1220)
draw_arrow(b_rfor, b_fwd, mid_y=1220)

# Associations / Compositions
# Team -> Player (Aggregation / Composition)
draw_arrow(b_player, b_team, style="composition", side="left-right")
# Player -> Deque<Season*>
draw_arrow(b_deque, b_player, style="composition", side="left-right")
# Deque -> Season
draw_arrow(b_season, b_deque, style="composition", side="top-bottom")
# Player -> Date
draw_arrow(b_date, b_player, style="composition", side="left-right")

# Save high-res
img_res = img.resize((W, H), Image.LANCZOS)
# Crop bounding box with margin
bbox = Image.eval(img_res.convert("L"), lambda p: 255 - p).getbbox()
if bbox:
    margin = 40
    img_res = img_res.crop((max(0, bbox[0] - margin), max(0, bbox[1] - margin),
                            min(W, bbox[2] + margin), min(H, bbox[3] + margin)))

img_res.save("diagram.png", "PNG", dpi=(300, 300))
print("Saved diagram.png successfully, dimensions:", img_res.size)