#import "bsuir-core/lib.typ": appendices, appendix, stp

// Номер первой страницы листинга в main.pdf (страница с заголовком «ПРИЛОЖЕНИЕ Г»).
// shortcut: задаётся вручную, обновить при изменении числа страниц перед приложением Г.
#let start-page = 39

#set text(font: "Times New Roman", size: 14pt, lang: "ru", overhang: false)
#set par(leading: 8.3pt, spacing: 8.3pt, justify: true)

#show: stp.with(
  lang: "ru",
  line-spacing: 18pt,
  mono-font: ("DejaVu Sans Mono", "Liberation Mono"),
)

// Зеркальные поля: 30 мм со стороны переплёта. Страницы с нечётным номером печатаются
// первыми, поэтому при чётном start-page переплёт переносится на другую сторону.
#set page(
  margin: (inside: 30mm, outside: 15mm, top: 20mm, bottom: 20mm),
  binding: if calc.odd(start-page) { left } else { right },
)

#show: appendices
#counter(heading).update(3)
#counter(page).update(start-page)

#appendix[Листинг программы]

#include "listings.typ"
