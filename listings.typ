#let code-font = ("DejaVu Sans Mono", "Liberation Mono")
#let code-size = 9.5pt
// При 9.5 pt DejaVu Sans Mono в ширину 165 мм помещается до 80 символов без мягкого переноса.
#let columns = 78

#let wrap-code-line(line, max-cols) = {
  let line = line.replace(regex("^(    )+"), m => "  " * calc.quo(m.text.len(), 4))
  let chars = line.clusters()
  if chars.len() <= max-cols { return line }

  let indent-len = 0
  while indent-len < chars.len() and chars.at(indent-len) == " " {
    indent-len += 1
  }
  let cont-indent = " " * calc.min(indent-len + 2, 16)
  let out = ()
  let rest = line
  let first = true

  while rest.clusters().len() > max-cols {
    let cs = rest.clusters()
    let min-pos = if first { indent-len + 8 } else { cont-indent.len() + 8 }
    let limit = calc.min(max-cols, cs.len() - 1)
    let split-at = -1
    let idx = limit
    while idx >= min-pos {
      let ch = cs.at(idx)
      if ch == " " or ch == "," or ch == "(" {
        split-at = if ch == " " { idx } else { idx + 1 }
        break
      }
      idx -= 1
    }
    if split-at <= min-pos {
      split-at = limit
    }
    let head = cs.slice(0, split-at).join(default: "").trim(at: end)
    let tail = cs.slice(split-at).join(default: "").trim(at: start)
    out.push(head)
    rest = cont-indent + tail
    first = false
  }
  if rest.trim() != "" {
    out.push(rest)
  }
  out.join("\n")
}

#let format-listing(source) = {
  source.split("\n").map(line => wrap-code-line(line, columns)).join("\n")
}

#let source-file(path) = {
  let filename = path.split("/").last()
  block(width: 100%, sticky: true, above: 8pt, below: 6pt,
    align(center, strong([Код файла #filename])),
  )
  block(width: 100%, breakable: true, above: 0pt, below: 6pt, {
    set par(first-line-indent: 0pt, justify: false, leading: 0.48em)
    raw(format-listing(read(path)), lang: "cpp", block: true)
  })
}

#show raw: set text(font: code-font, size: code-size)

#for path in (
  "src/exceptions.h",
  "src/exceptions.cpp",
  "src/input.h",
  "src/input.cpp",
  "src/file_manager.h",
  "src/file_manager.cpp",
  "src/iterator.h",
  "src/iterator.cpp",
  "src/deque.h",
  "src/deque.cpp",
  "src/stack.h",
  "src/stack.cpp",
  "src/algorithms.h",
  "src/algorithms.cpp",
  "src/menu.h",
  "src/menu.cpp",
  "src/types.h",
  "src/types.cpp",
  "src/date.h",
  "src/date.cpp",
  "src/seasons.h",
  "src/seasons.cpp",
  "src/player.h",
  "src/player.cpp",
  "src/goalie.h",
  "src/goalie.cpp",
  "src/field_player.h",
  "src/field_player.cpp",
  "src/defender.h",
  "src/defender.cpp",
  "src/forward.h",
  "src/forward.cpp",
  "src/positions.h",
  "src/positions.cpp",
  "src/undo.h",
  "src/undo.cpp",
  "src/team.h",
  "src/team.cpp",
  "src/main.cpp",
) {
  source-file(path)
}
