// Диаграмма классов в стиле ГОСТ (актуальная архитектура src/, 4 уровня наследования).
// У методов с параметрами в скобках указано троеточие (...), без параметров — ().

#let _row(body, align-to: left) = block(
  width: 100%, height: 13.0pt, inset: (x: 5.5pt), clip: true,
  align(align-to + horizon, body),
)
#let _member(t, is-static, is-abstract) = _row({
  set text(style: if is-abstract { "italic" } else { "normal" })
  if is-static { underline(t) } else { t }
})
#let _section(items) = block(width: 100%, inset: (y: 2.5pt), spacing: 0pt, {
  if items.len() == 0 { block(height: 13.0pt) }
  for (t, st, ab) in items { _member(t, st, ab) }
})
#let _calc-h(stereo, attrs, methods, hide-attrs, hide-methods) = {
  let h = (if stereo != none { 31.0pt } else { 18.0pt }) + 3.5pt
  if not hide-attrs {
    h += 0.75pt + calc.max(1, attrs.len()) * 13.0pt + 5.0pt
  }
  if not hide-methods {
    h += 0.75pt + calc.max(1, methods.len()) * 13.0pt + 5.0pt
  }
  h
}
#let _class(
  x, y, cw, stereo, name, is-abstract, attrs, methods,
  hide-attrs: false, hide-methods: false,
) = {
  let ch = _calc-h(stereo, attrs, methods, hide-attrs, hide-methods)
  place(dx: x, dy: y, block(
    width: cw, height: ch, stroke: 0.75pt + rgb("#000000"),
    fill: rgb("#ffffff"), radius: 0.00pt, clip: true, inset: 0.75pt,
    stack(
      block(width: 100%, fill: rgb("#ffffff"), inset: (y: 2.5pt), spacing: 0pt, {
        if stereo != none { _row(align-to: center, text(size: 8.2pt, stereo)) }
        _row(align-to: center, {
          text(
            size: 10.2pt, weight: "bold",
            style: if is-abstract { "italic" } else { "normal" },
            name,
          )
        })
      }),
      if not hide-attrs { block(width: 100%, height: 0.75pt, fill: rgb("#000000")) },
      if not hide-attrs { _section(attrs) },
      if not hide-methods { block(width: 100%, height: 0.75pt, fill: rgb("#000000")) },
      if not hide-methods { _section(methods) },
    ),
  ))
}
#let _corner(x, y, w, h, content) = place(dx: x, dy: y, block(
  width: w, height: h,
  stroke: (paint: rgb("#000000"), thickness: 0.75pt, dash: (4.0pt, 2.5pt)),
  fill: rgb("#ffffff"), clip: true, inset: (x: 3pt, y: 1.5pt),
  align(center + horizon, text(size: 8.2pt, content)),
))
#let _edge(..pts) = {
  let pts = pts.pos()
  for i in range(pts.len() - 1) {
    place(line(start: pts.at(i), end: pts.at(i + 1), stroke: (paint: rgb("#000000"), thickness: 0.75pt)))
  }
}
#let _dashed-edge(..pts) = {
  let pts = pts.pos()
  for i in range(pts.len() - 1) {
    place(line(start: pts.at(i), end: pts.at(i + 1), stroke: (paint: rgb("#000000"), thickness: 0.75pt, dash: (4.5pt, 3.0pt))))
  }
}
#let _inherit-up(x, y) = place(polygon(
  fill: white, stroke: 0.75pt + rgb("#000000"),
  (x, y), (x + 4.5pt, y + 9pt), (x - 4.5pt, y + 9pt),
))
#let _open-left(x, y) = {
  _edge((x + 7pt, y - 3.5pt), (x, y), (x + 7pt, y + 3.5pt))
}
#let _open-right(x, y) = {
  _edge((x - 7pt, y - 3.5pt), (x, y), (x - 7pt, y + 3.5pt))
}
#let _open-down(x, y) = {
  _edge((x - 3.5pt, y - 7pt), (x, y), (x + 3.5pt, y - 7pt))
}
#let _comp-left(x, y) = place(polygon(
  fill: rgb("#000000"), stroke: 0.75pt + rgb("#000000"),
  (x, y), (x - 6pt, y - 3.5pt), (x - 12pt, y), (x - 6pt, y + 3.5pt),
))
#let _comp-up(x, y) = place(polygon(
  fill: rgb("#000000"), stroke: 0.75pt + rgb("#000000"),
  (x, y), (x - 3.5pt, y - 6pt), (x, y - 12pt), (x + 3.5pt, y - 6pt),
))
#let _mult(x, y, t) = place(dx: x, dy: y, text(size: 8.2pt, t))
#let _comp-right(x, y) = place(polygon(
  fill: rgb("#000000"), stroke: 0.75pt + rgb("#000000"),
  (x, y), (x + 6pt, y - 3.5pt), (x + 12pt, y), (x + 6pt, y + 3.5pt),
))

#let diagram(scale: 100%) = {
  set text(font: ("GOST type A", "Times New Roman", "Liberation Serif"), size: 9.8pt, fill: rgb("#000000"), lang: "ru", top-edge: "ascender", bottom-edge: "descender")
  set par(first-line-indent: 0pt, justify: false, leading: 0.25em)
  set block(spacing: 0pt)
  let body = box(width: 2050pt, height: 1320pt, {
    // =========================================================================
    // 1. ИЕРАРХИЯ ИСКЛЮЧЕНИЙ (верх-лево)
    // =========================================================================
    _class(180pt, 15pt, 215pt, none, "AppException", false, (
      ("# code: int", false, false),
      ("# message: std::string", false, false),
    ), (
      ("+ AppException(...)", false, false),
      ("+ getCode(): int", false, false),
      ("+ getMessage(): const std::string&", false, false),
      ("+ what(): const char*", false, false),
    ))

    _class(15pt, 160pt, 175pt, none, "InputException", false, (
      ("- field: std::string", false, false),
    ), (
      ("+ InputException(...)", false, false),
      ("+ getField(): const std::string&", false, false),
    ))

    _class(202pt, 160pt, 185pt, none, "FileException", false, (
      ("- filename: std::string", false, false),
      ("- line: int", false, false),
    ), (
      ("+ FileException(...)", false, false),
      ("+ getFilename(): const std::string&", false, false),
      ("+ getLine(): int", false, false),
    ))

    _class(399pt, 160pt, 165pt, none, "ContainerException", false, (
      ("- index: int", false, false),
    ), (
      ("+ ContainerException(...)", false, false),
      ("+ getIndex(): int", false, false),
    ))

    // Наследование исключений -> AppException (y_bottom = 15 + 111 = 126)
    _edge((102pt, 160pt), (102pt, 144pt), (481pt, 144pt), (481pt, 160pt))
    _edge((294pt, 160pt), (294pt, 144pt))
    _edge((287pt, 144pt), (287pt, 126pt))
    _inherit-up(287pt, 126pt)

    // =========================================================================
    // 2. ИЕРАРХИЯ ФАЙЛОВОГО ВВОДА-ВЫВОДА (ЛР 6)
    // =========================================================================
    _class(145pt, 290pt, 255pt, none, "File", false, (
      ("# filePath: std::string", false, false),
    ), (
      ("+ File(...)", false, false),
      ("+ getPath(): const std::string&", false, false),
      ("+ openWrite(...): std::ofstream", false, false),
      ("+ openRead(...): std::ifstream", false, false),
    ))

    _class(15pt, 495pt, 255pt, none, "TextFile", false, (), (
      ("+ TextFile(...)", false, false),
      ("+ save(...): void", false, false),
      ("+ load(...): void", false, false),
    ), hide-attrs: true)
    _corner(235pt, 484pt, 35pt, 18pt, "T")

    _class(295pt, 495pt, 255pt, none, "BinaryFile", false, (), (
      ("+ BinaryFile(...)", false, false),
      ("+ save(...): void", false, false),
      ("+ load(...): void", false, false),
    ), hide-attrs: true)
    _corner(515pt, 484pt, 35pt, 18pt, "T")

    // Наследование TextFile, BinaryFile -> File (File bottom = 388)
    _edge((142pt, 495pt), (142pt, 470pt), (422pt, 470pt), (422pt, 495pt))
    _edge((272pt, 470pt), (272pt, 388pt))
    _inherit-up(272pt, 388pt)

    // =========================================================================
    // 3. ШАБЛОННЫЕ КОНТЕЙНЕРЫ, ИТЕРАТОРЫ, АЛГОРИТМЫ, МЕНЮ, UNDO (низ-лево)
    // =========================================================================
    _class(15pt, 610pt, 250pt, none, "Deque", false, (
      ("- head: DequeNode<T>*", false, false),
      ("- tail: DequeNode<T>*", false, false),
      ("- count: int", false, false),
    ), (
      ("+ Deque()", false, false),
      ("+ pushBack(...): void", false, false),
      ("+ pushFront(...): void", false, false),
      ("+ popBack(): void", false, false),
      ("+ popFront(): void", false, false),
      ("+ insertAt(...): void", false, false),
      ("+ eraseAt(...): void", false, false),
      ("+ erase(...): Iterator", false, false),
      ("+ front(): T&", false, false),
      ("+ back(): T&", false, false),
      ("+ operator[](...): T&", false, false),
      ("+ operator+=(...): Deque&", false, false),
      ("+ size(): int", false, false),
      ("+ empty(): bool", false, false),
      ("+ begin(): Iterator", false, false),
      ("+ end(): Iterator", false, false),
      ("+ cbegin(): ConstIterator", false, false),
      ("+ cend(): ConstIterator", false, false),
    ))
    _corner(230pt, 599pt, 35pt, 18pt, "T")

    _class(300pt, 610pt, 240pt, none, "DequeNode", false, (
      ("- data: T", false, false),
      ("- prev: DequeNode<T>*", false, false),
      ("- next: DequeNode<T>*", false, false),
    ), (
      ("+ DequeNode(...)", false, false),
    ))
    _corner(505pt, 599pt, 35pt, 18pt, "T")
    _edge((265pt, 650pt), (300pt, 650pt))
    _comp-right(265pt, 650pt)
    _open-right(300pt, 650pt)
    _mult(272pt, 635pt, "0..*")

    _class(300pt, 725pt, 240pt, none, "DequeIterator", false, (
      ("- current: DequeNode<T>*", false, false),
      ("- owner: const Deque<T>*", false, false),
    ), (
      ("+ DequeIterator(...)", false, false),
      ("+ operator*(): T&", false, false),
      ("+ operator->(): T*", false, false),
      ("+ operator++(): DequeIterator&", false, false),
      ("+ operator--(): DequeIterator&", false, false),
      ("+ operator==(...): bool", false, false),
      ("+ operator!=(...): bool", false, false),
    ))
    _corner(505pt, 714pt, 35pt, 18pt, "T")
    _dashed-edge((300pt, 795pt), (265pt, 795pt))
    _open-left(265pt, 795pt)

    _class(300pt, 900pt, 240pt, none, "ConstDequeIterator", false, (
      ("- current: const DequeNode<T>*", false, false),
      ("- owner: const Deque<T>*", false, false),
    ), (
      ("+ ConstDequeIterator(...)", false, false),
      ("+ operator*(): const T&", false, false),
      ("+ operator->(): const T*", false, false),
      ("+ operator++(): ConstDequeIterator&", false, false),
      ("+ operator--(): ConstDequeIterator&", false, false),
      ("+ operator==(...): bool", false, false),
      ("+ operator!=(...): bool", false, false),
    ))
    _corner(505pt, 889pt, 35pt, 18pt, "T")
    _dashed-edge((300pt, 908pt), (265pt, 908pt))
    _open-left(265pt, 908pt)

    _class(15pt, 940pt, 250pt, none, "Stack", false, (
      ("- data: T*", false, false),
      ("- topIndex: int", false, false),
      ("- capacity: int", false, false),
    ), (
      ("+ Stack()", false, false),
      ("+ push(...): void", false, false),
      ("+ pop(): T", false, false),
      ("+ top(): T&", false, false),
      ("+ size(): int", false, false),
      ("+ empty(): bool", false, false),
      ("+ clear(): void", false, false),
    ))
    _corner(230pt, 929pt, 35pt, 18pt, "T")

    _class(15pt, 1125pt, 250pt, none, "UndoRecord", false, (
      ("- kind: UndoKind", false, false),
      ("- targetNumber: int", false, false),
      ("- snapshot: T", false, false),
      ("- index: int", false, false),
      ("- description: std::string", false, false),
    ), (
      ("+ makeAdd(...): UndoRecord<T>", true, false),
      ("+ makeRemove(...): UndoRecord<T>", true, false),
      ("+ makeEdit(...): UndoRecord<T>", true, false),
      ("+ getDescription(): const std::string&", false, false),
      ("+ apply(...): void", false, false),
    ))
    _corner(230pt, 1114pt, 35pt, 18pt, "T")

    _class(300pt, 1065pt, 240pt, none, "Algorithms", false, (), (
      ("+ findIf(...): It", true, false),
      ("+ countIf(...): int", true, false),
      ("+ forEach(...): void", true, false),
      ("+ sort(...): void", true, false),
    ), hide-attrs: true)

    _class(300pt, 1180pt, 240pt, none, "Menu", false, (
      ("- title: std::string", false, false),
      ("- target: T*", false, false),
      ("- items: MenuItem<T>*", false, false),
      ("- count: int", false, false),
    ), (
      ("+ Menu(...)", false, false),
      ("+ addItem(...): Menu&", false, false),
      ("+ run(...): void", false, false),
    ))
    _corner(505pt, 1169pt, 35pt, 18pt, "T")
    _edge((540pt, 1260pt), (1710pt, 1260pt), (1710pt, 990pt))
    _comp-right(540pt, 1260pt)
    _edge((1706.5pt, 997pt), (1710pt, 990pt), (1713.5pt, 997pt))
    _mult(1718pt, 995pt, "0..*")

    // =========================================================================
    // 4. СТРУКТУРЫ ДАТЫ И СЕЗОНОВ + 4-УРОВНЕВАЯ ИЕРАРХИЯ ИГРОКОВ (центр)
    // =========================================================================
    _class(590pt, 15pt, 210pt, none, "Date", false, (
      ("- day: int", false, false),
      ("- month: int", false, false),
      ("- year: int", false, false),
    ), (
      ("+ Date(...)", false, false),
      ("+ isValid(): bool", false, false),
      ("+ toString(): std::string", false, false),
      ("+ fromString(...): Date", true, false),
      ("+ today(): Date", true, false),
      ("+ toDays(): int", false, false),
      ("+ writeBinary(...): void", false, false),
      ("+ readBinary(...): void", false, false),
    ))

    _class(845pt, 15pt, 320pt, "«abstract»", "Player", true, (
      ("# number: int", false, false),
      ("# surname: std::string", false, false),
      ("# name: std::string", false, false),
      ("# birthDate: Date", false, false),
      ("# position: Position", false, false),
      ("# height: int", false, false),
      ("# weight: int", false, false),
      ("# hand: Hand", false, false),
      ("# status: Status", false, false),
      ("# active: bool", false, false),
      ("# contractEnd: Date", false, false),
      ("# games: int", false, false),
      ("# penaltyMinutes: int", false, false),
      ("# seasonsCount: int", false, false),
    ), (
      ("+ Player(...)", false, false),
      ("+ ~Player()", false, false),
      ("+ setField(...): void", false, false),
      ("+ age(): int", false, false),
      ("+ daysToContractEnd(): int", false, false),
      ("+ rating(): double", false, true),
      ("+ seasonRating(...): double", false, true),
      ("+ seasonYear(...): int", false, true),
      ("+ dynamicsText(...): std::string", false, true),
      ("+ hasField(...): bool", false, false),
      ("+ fieldNumber(...): double", false, false),
      ("+ fieldText(...): std::string", false, false),
      ("+ ratingChange(): double", false, false),
      ("+ write(...): void", false, false),
      ("+ read(...): void", false, false),
      ("+ writeBinary(...): void", false, false),
      ("+ readBinary(...): void", false, false),
      ("+ tableRow(): std::string", false, false),
      ("+ tableHeader(): std::string", true, false),
    ))

    // Композиция Player ◆---> Date
    _edge((845pt, 110pt), (800pt, 110pt))
    _comp-left(845pt, 110pt)
    _open-left(800pt, 110pt)
    _mult(808pt, 95pt, "2")

    _class(590pt, 255pt, 210pt, none, "GoalieSeason", false, (
      ("- year: int", false, false),
      ("- games: int", false, false),
      ("- minutes: int", false, false),
      ("- shots: int", false, false),
      ("- goalsAgainst: int", false, false),
      ("- shutouts: int", false, false),
    ), (
      ("+ GoalieSeason(...)", false, false),
      ("+ gaa(): double", false, false),
      ("+ savePercent(): double", false, false),
      ("+ writeBinary(...): void", false, false),
      ("+ readBinary(...): void", false, false),
    ))

    _class(1210pt, 255pt, 220pt, none, "SkaterSeason", false, (
      ("- year: int", false, false),
      ("- games: int", false, false),
      ("- goals: int", false, false),
      ("- assists: int", false, false),
      ("- penaltyMinutes: int", false, false),
    ), (
      ("+ SkaterSeason(...)", false, false),
      ("+ points(): int", false, false),
      ("+ writeBinary(...): void", false, false),
      ("+ readBinary(...): void", false, false),
    ))

    // Уровень 2: Goalie и FieldPlayer (Player bottom ~ 490)
    _class(590pt, 540pt, 255pt, none, "Goalie", false, (
      ("- minutes: int", false, false),
      ("- shots: int", false, false),
      ("- goalsAgainst: int", false, false),
      ("- shutouts: int", false, false),
      ("- seasons: std::vector<GoalieSeason>", false, false),
    ), (
      ("+ Goalie(...)", false, false),
      ("+ gaa(): double", false, false),
      ("+ savePercent(): double", false, false),
      ("+ addSeason(...): void", false, false),
      ("+ removeSeason(...): void", false, false),
      ("+ operator+=(...): Goalie&", false, false),
      ("+ bestSeason(): int", false, false),
      ("+ rating(): double", false, false),
      ("+ write(...): void", false, false),
      ("+ read(...): void", false, false),
      ("+ writeBinary(...): void", false, false),
      ("+ readBinary(...): void", false, false),
    ))

    // Композиция Goalie -> GoalieSeason (GoalieSeason bottom = 431)
    _edge((695pt, 540pt), (695pt, 431pt))
    _comp-up(695pt, 540pt)
    _edge((691.5pt, 438pt), (695pt, 431pt), (698.5pt, 438pt))
    _mult(703pt, 436pt, "0..*")

    _class(995pt, 540pt, 260pt, "«abstract»", "FieldPlayer", true, (
      ("# goals: int", false, false),
      ("# assists: int", false, false),
      ("# seasons: std::vector<SkaterSeason>", false, false),
    ), (
      ("+ FieldPlayer(...)", false, false),
      ("+ points(): int", false, false),
      ("+ pointsPerGame(): double", false, false),
      ("+ addSeason(...): void", false, false),
      ("+ removeSeason(...): void", false, false),
      ("+ operator+=(...): FieldPlayer&", false, false),
      ("+ bestSeason(): int", false, false),
      ("+ write(...): void", false, false),
      ("+ read(...): void", false, false),
      ("+ writeBinary(...): void", false, false),
      ("+ readBinary(...): void", false, false),
    ))

    // Композиция FieldPlayer -> SkaterSeason (SkaterSeason bottom = 405)
    _edge((1255pt, 595pt), (1320pt, 595pt), (1320pt, 405pt))
    _comp-right(1255pt, 595pt)
    _edge((1316.5pt, 412pt), (1320pt, 405pt), (1323.5pt, 412pt))
    _mult(1328pt, 410pt, "0..*")

    // Наследование Level 2 -> Player (Player bottom = 490)
    _edge((745pt, 540pt), (745pt, 515pt), (1125pt, 515pt), (1125pt, 540pt))
    _edge((1005pt, 515pt), (1005pt, 490pt))
    _inherit-up(1005pt, 490pt)

    // Уровень 3: Defender и Forward (FieldPlayer bottom = 768)
    _class(790pt, 845pt, 235pt, "«abstract»", "Defender", true, (
      ("# plusMinus: int", false, false),
      ("# blockedShots: int", false, false),
    ), (
      ("+ Defender(...)", false, false),
      ("+ getPlusMinus(): int", false, false),
      ("+ getBlockedShots(): int", false, false),
      ("+ rating(): double", false, false),
      ("+ writeBinary(...): void", false, false),
      ("+ readBinary(...): void", false, false),
    ))

    _class(1170pt, 845pt, 255pt, "«abstract»", "Forward", true, (
      ("# shotsOnGoal: int", false, false),
      ("# gameWinningGoals: int", false, false),
    ), (
      ("+ Forward(...)", false, false),
      ("+ getShotsOnGoal(): int", false, false),
      ("+ getGameWinningGoals(): int", false, false),
      ("+ rating(): double", false, false),
      ("+ writeBinary(...): void", false, false),
      ("+ readBinary(...): void", false, false),
    ))

    // Наследование Level 3 -> FieldPlayer (FieldPlayer bottom = 768)
    _edge((907pt, 845pt), (907pt, 808pt), (1297pt, 808pt), (1297pt, 845pt))
    _edge((1125pt, 808pt), (1125pt, 768pt))
    _inherit-up(1125pt, 768pt)

    // Уровень 4: конкретные амплуа (Defender/Forward bottom = 995)
    _class(615pt, 1085pt, 190pt, none, "LeftDefender", false, (), (
      ("+ LeftDefender(...)", false, false),
    ), hide-attrs: true)

    _class(820pt, 1085pt, 195pt, none, "RightDefender", false, (), (
      ("+ RightDefender(...)", false, false),
    ), hide-attrs: true)

    _edge((710pt, 1085pt), (710pt, 1045pt), (917pt, 1045pt), (917pt, 1085pt))
    _edge((907pt, 1045pt), (907pt, 995pt))
    _inherit-up(907pt, 995pt)

    _class(1035pt, 1085pt, 235pt, none, "CenterForward", false, (
      ("- faceoffsWon: int", false, false),
      ("- faceoffsTotal: int", false, false),
    ), (
      ("+ CenterForward(...)", false, false),
      ("+ faceoffPercent(): double", false, false),
      ("+ rating(): double", false, false),
      ("+ writeBinary(...): void", false, false),
      ("+ readBinary(...): void", false, false),
    ))

    _class(1285pt, 1085pt, 185pt, none, "LeftForward", false, (), (
      ("+ LeftForward(...)", false, false),
    ), hide-attrs: true)

    _class(1485pt, 1085pt, 190pt, none, "RightForward", false, (), (
      ("+ RightForward(...)", false, false),
    ), hide-attrs: true)

    _edge((1152pt, 1085pt), (1152pt, 1045pt), (1580pt, 1045pt), (1580pt, 1085pt))
    _edge((1377pt, 1085pt), (1377pt, 1045pt))
    _edge((1297pt, 1045pt), (1297pt, 995pt))
    _inherit-up(1297pt, 995pt)

    // =========================================================================
    // 5. КОНТЕЙНЕР КОМАНДЫ TEAM И ПЕРЕЧИСЛЕНИЯ (справа)
    // =========================================================================
    _class(1510pt, 15pt, 515pt, none, "Team", false, (
      ("- goalies: Deque<Goalie>", false, false),
      ("- leftDefenders: Deque<LeftDefender>", false, false),
      ("- rightDefenders: Deque<RightDefender>", false, false),
      ("- centerForwards: Deque<CenterForward>", false, false),
      ("- leftForwards: Deque<LeftForward>", false, false),
      ("- rightForwards: Deque<RightForward>", false, false),
      ("- goalieUndo: Stack<UndoRecord<Goalie>>", false, false),
      ("- leftDefenderUndo: Stack<UndoRecord<LeftDefender>>", false, false),
      ("- rightDefenderUndo: Stack<UndoRecord<RightDefender>>", false, false),
      ("- centerForwardUndo: Stack<UndoRecord<CenterForward>>", false, false),
      ("- leftForwardUndo: Stack<UndoRecord<LeftForward>>", false, false),
      ("- rightForwardUndo: Stack<UndoRecord<RightForward>>", false, false),
      ("- actionHistory: std::deque<std::string>", false, false),
    ), (
      ("- matches(...): bool", true, false),
      ("- comesBefore(...): bool", true, false),
      ("- readFieldValue(...): std::string", true, false),
      ("- findStepInDeque(...): Deque<T>", true, false),
      ("- loadPlayersFileInto(...): void", true, false),
      ("- loadSeasonsInto(...): void", true, false),
      ("+ Team()", false, false),
      ("+ hasNumber(...): bool", false, false),
      ("+ size(): int", false, false),
      ("+ clear(): void", false, false),
      ("+ printRole(...): void", true, false),
      ("+ addToRole(...): void", false, false),
      ("+ removeFromRole(...): void", false, false),
      ("+ removeSeasonInRole(...): void", false, false),
      ("+ editInRole(...): void", false, false),
      ("+ addSeasonInRole(...): void", false, false),
      ("+ findInRole(...): Deque<T>", true, false),
      ("+ sortRole(...): Deque<T>", false, false),
      ("+ findBestWorstInRole(...): Deque<T>", false, false),
      ("+ suggestReplacementInRole(...): void", true, false),
      ("+ showRatingChangeInRole(...): void", true, false),
      ("+ undoRole(...): void", false, false),
      ("+ print(...): void", false, false),
      ("+ recordHistory(...): void", false, false),
      ("+ printHistory(...): void", false, false),
      ("+ loadFromFile(...): void", false, false),
      ("+ loadAllRoleFiles(...): void", false, false),
      ("+ saveToFile(...): void", false, false),
      ("+ loadFromBinary(...): void", false, false),
      ("+ saveToBinary(...): void", false, false),
    ))

    // Зависимость Team - - -> Player (matches/comesBefore)
    _dashed-edge((1510pt, 110pt), (1165pt, 110pt))
    _open-left(1165pt, 110pt)

    // Перечисления под Team
    _class(1510pt, 620pt, 160pt, "«enumeration»", "Position", false, (
      ("Goalie", false, false),
      ("LeftDefender", false, false),
      ("RightDefender", false, false),
      ("CenterForward", false, false),
      ("LeftForward", false, false),
      ("RightForward", false, false),
    ), (), hide-methods: true)

    _class(1690pt, 620pt, 150pt, "«enumeration»", "Status", false, (
      ("Ready", false, false),
      ("Injured", false, false),
      ("Suspended", false, false),
    ), (), hide-methods: true)

    _class(1860pt, 620pt, 165pt, "«enumeration»", "Op", false, (
      ("Equal", false, false),
      ("NotEqual", false, false),
      ("Less", false, false),
      ("LessOrEqual", false, false),
      ("Greater", false, false),
      ("GreaterOrEqual", false, false),
    ), (), hide-methods: true)

    _class(1690pt, 745pt, 150pt, "«enumeration»", "Hand", false, (
      ("Left", false, false),
      ("Right", false, false),
    ), (), hide-methods: true)

    _class(1510pt, 770pt, 160pt, "«enumeration»", "UndoKind", false, (
      ("Add", false, false),
      ("Remove", false, false),
      ("Edit", false, false),
    ), (), hide-methods: true)

    _class(1860pt, 770pt, 165pt, "«enumeration»", "Field", false, (
      ("Number .. Active", false, false),
      ("ContractEnd, ContractDays", false, false),
      ("Games, PenaltyMinutes", false, false),
      ("Goals, Assists, Points", false, false),
      ("Rating, Gaa, SavePercent", false, false),
      ("Shutouts", false, false),
    ), (), hide-methods: true)

    _class(1510pt, 905pt, 240pt, "«struct»", "MenuItem", false, (
      ("+ title: std::string", false, false),
      ("+ action: std::function<void(T&)>", false, false),
    ), (
      ("+ MenuItem(...)", false, false),
    ))
    _corner(1715pt, 894pt, 35pt, 18pt, "T")
  })
  if scale == 100% { body } else { std.scale(scale, reflow: true, body) }
}
