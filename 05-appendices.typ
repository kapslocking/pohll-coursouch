#import "bsuir-core/lib.typ": appendices, appendix, drawing-sheet, vedomost, vedomost-section
#import "drawings/classes.typ": diagram
#import "drawings/suggest-replacement-flow.typ": suggest-replacement-flow
#import "drawings/find-step-flow.typ": find-step-flow

#show: appendices

#let course-drawing = drawing-sheet.with(
  lang: "ru",
  font: "GOST type A",
  author: [Капшуль],
  reviewer: [Ковальчук],
  group: [ЭВМ, гр. 550503],
)

// === ПРИЛОЖЕНИЕ А ===
#appendix[Диаграмма классов] <app-class-diagram>

#course-drawing(
  paper: "a1",
  flipped: true,
  doc-code: [БГУИР КР 6-05-0611-05 308 ПД1],
  title: [Диаграмма классов],
)[
  #align(center + horizon, diagram(scale: 103%))
]

// === ПРИЛОЖЕНИЕ Б ===
#appendix[Схема алгоритма подбора замены игрока] <app-suggest-replacement>

#course-drawing(
  paper: "a3",
  flipped: true,
  grid: true,
  grid-step: (36mm, 18mm),
  grid-cols: 10,
  grid-rows: 11,
  grid-subrows: false,
  grid-row-align: "center",
  grid-origin-align: true,
  lit: [Т],
  doc-code: [БГУИР КР 6-05-0611-05 308 ПД2],
  title: [Схема алгоритма метода suggestReplacementInRole],
)[
  #suggest-replacement-flow()
]

// === ПРИЛОЖЕНИЕ В ===
#appendix[Схема алгоритма пошагового поиска] <app-find-step>

#course-drawing(
  paper: "a3",
  flipped: true,
  grid: true,
  grid-step: (36mm, 18mm),
  grid-cols: 10,
  grid-rows: 11,
  grid-subrows: false,
  grid-row-align: "center",
  grid-origin-align: true,
  lit: [Т],
  doc-code: [БГУИР КР 6-05-0611-05 308 ПД3],
  title: [Схема алгоритма метода findStepInDeque],
)[
  #find-step-flow()
]

// === ПРИЛОЖЕНИЕ Г ===
#appendix[Листинг программы] <app-listing>

#include "listings.typ"

// === ВЕДОМОСТЬ ДОКУМЕНТОВ ===
#vedomost(
  lang: "ru",
  font: "GOST type A",
  doc-code: [БГУИР КР 6-05-0611-05 308 Д1],
  author: [Капшуль],
  reviewer: [Ковальчук],
  group: [ЭВМ, гр. 550503],
  lit: "Т",
  rows: (
    ([], [], []),
    vedomost-section[Графические документы],
    ([], [], []),
    ([БГУИР КР 6-05-0611-05 308 ПД1], [Диаграмма классов], [А1]),
    ([], [], []),
    ([БГУИР КР 6-05-0611-05 308 ПД2], [Схема алгоритма метода suggestReplacementInRole], [А3]),
    ([], [], []),
    ([БГУИР КР 6-05-0611-05 308 ПД3], [Схема алгоритма метода findStepInDeque], [А3]),
    ([], [], []),
    vedomost-section[Текстовые документы],
    ([], [], []),
    ([БГУИР КР 6-05-0611-05 308 ПЗ], [Программа «Сведения об игроках], [#context [#counter(page).final().first() с.]]),
    ([], [хоккейной команды». Пояснительная записка], []),
  ),
)
