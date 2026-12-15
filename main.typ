#import "bsuir-core/lib.typ": no-page-number, stp
#import "title.typ": course-project-title

#set page(margin: (left: 30mm, right: 15mm, top: 20mm, bottom: 20mm))
#set text(font: "Times New Roman", size: 14pt, lang: "ru", overhang: false)
#set par(leading: 8.3pt, spacing: 8.3pt, justify: true)
#show math.equation: set text(font: "STIX Two Math", size: 14pt)

#course-project-title()

#show math.equation: it => {
  show ".": ","
  if it.block { pad(y: 0.5em, it) } else { it }
}

#set math.equation(numbering: none)
// Шаг строк для текста и простых перечислений по СТП 01-2024.
#let stp-line-step = 18pt

// ==========================================
// ТЕКСТ КУРСОВОЙ РАБОТЫ
// ==========================================

#include "task-sheet.typ"

#show: stp.with(
  lang: "ru",
  line-spacing: 18pt,
  mono-font: ("DejaVu Sans Mono", "Liberation Mono"),
)

// ====================================================
// АВТОМАТИЧЕСКАЯ ПУНКТУАЦИЯ ДЛЯ СПИСКОВ (СТП 01-2024)
// ====================================================

#show list: it => {
  set par(first-line-indent: (amount: 1.25cm, all: true), spacing: stp-line-step - 14pt)
  for (i, item) in it.children.enumerate() {
    let delim = if i == it.children.len() - 1 [.] else [;]
    par()[-- #item.body#delim]
  }
}

#show enum: it => {
  let start = if it.start == auto { 1 } else { it.start }
  for (i, item) in it.children.enumerate() {
    let n = if item.number in (auto, none) { start + i } else { item.number }
    par(first-line-indent: (amount: 1.25cm, all: true))[#n. #item.body]
  }
}

#no-page-number()
#heading(numbering: none, outlined: false)[СОДЕРЖАНИЕ]
#{
  show outline.entry: it => {
    set grid(align: left + bottom)
    it
  }
  outline(title: none, depth: 2, indent: auto)
}

= Введение

Развитие информационных технологий обуславливает постоянный рост требований к учёту данных в спорте. Хоккейная команда включает вратарей, защитников и нападающих, для каждого из которых ведутся персональные сведения, игровые характеристики и статистика по сезонам. Ручной учёт или использование обычных электронных таблиц приводит к ошибкам в данных, дублированию номеров игроков и потере актуальных сведений о составе.

Актуальность темы обусловлена необходимостью автоматизации учёта игроков хоккейной команды с помощью локальной информационной системы, которая структурированно хранит данные по амплуа, обеспечивает быстрый поиск, сортировку и формирование отчётов.

Целью курсовой работы является проектирование и разработка программы учёта сведений об игроках хоккейной команды на языке C++ с использованием объектно-ориентированного подхода.

Для достижения поставленной цели необходимо решить следующие задачи:
- проанализировать предметную область и существующие системы-аналоги, обосновать выбор технологий
- спроектировать иерархию классов для разных амплуа игроков (не менее трёх уровней наследования)
- реализовать собственные шаблонные контейнеры (двунаправленную очередь с итератором и стек) и собственные алгоритмы
- разработать функции добавления, редактирования, удаления, поиска, сортировки, формирования отчётов и отмены действий (Undo)
- обеспечить хранение данных в текстовых и бинарных файлах, обработку исключительных ситуаций и провести тестирование программы

#include "01-literature-review.typ"

#include "02-functional-design.typ"

#include "03-program-modules.typ"

#include "04-results.typ"

#bibliography("refs.yml")

#include "05-appendices.typ"
