// Общий рендерер JSON-моделей блок-схем на базе bsuir-core/src/block-schemes/lib.typ.
#import "../bsuir-core/src/block-schemes/lib.typ" as bsuir-blocks

#let draw-flowchart(data, blocks: bsuir-blocks, debug: false) = {
  assert(data.version == 1, message: "Unsupported flowchart version")
  let constructors = (
    terminal: blocks.terminal,
    process: blocks.process,
    predefined: blocks.predefined,
    decision: blocks.decision,
    "input-output": blocks.input-output,
    "loop-start": blocks.loop-start,
    "loop-end": blocks.loop-end,
    connector: blocks.connector,
  )
  let grid-cfg = data.at("grid", default: none)
  let unit = if grid-cfg != none { grid-cfg.at("unit", default: 20) * 1mm } else { 20mm }
  let grid = if grid-cfg != none {
    blocks.grid-layout(
      col-step: grid-cfg.colStep * 1mm,
      row-step: grid-cfg.rowStep * 1mm,
      unit: unit,
    )
  } else { none }

  let content(body, emphasis: none) = {
    for (index, line) in body.split("\n").enumerate() {
      if index > 0 { linebreak() }
      if emphasis != none and emphasis.text in line {
        for (part, fragment) in line.split(emphasis.text).enumerate() {
          if part > 0 { text(size: emphasis.size * 1pt, emphasis.text) }
          text(fragment)
        }
      } else { text(line) }
    }
  }
  let resolve-xy(item) = {
    if "cell" in item {
      assert(grid != none, message: "Node uses cell but flowchart has no grid section")
      let (cx, cy) = (grid.cell)(item.cell.col, item.cell.row)
      let dx = item.at("dx", default: 0) * 1mm
      let dy = item.at("dy", default: 0) * 1mm
      (cx + dx, cy + dy)
    } else {
      (item.position.x * 1mm, item.position.y * 1mm)
    }
  }
  let nodes = (:)
  for item in data.nodes {
    assert(item.id not in nodes, message: "Duplicate node ID: " + item.id)
    let (nx, ny) = resolve-xy(item)
    let body = content(item.text, emphasis: item.at("emphasis", default: none))
    let zone = if "zone" in item {
      item.zone
    } else if "cell" in item and grid != none {
      (grid.zone-id)(item.cell.col, item.cell.row)
    } else { none }
    let built = if item.kind == "connector" {
      blocks.connector(nx, ny, body, diameter: unit / 2, zone: zone)
    } else if item.kind == "terminal" {
      blocks.terminal(nx, ny, body, width: 2 * unit, height: unit / 2, zone: zone)
    } else {
      constructors.at(item.kind)(nx, ny, body, width: 2 * unit, height: unit, zone: zone)
    }
    nodes.insert(item.id, built)
  }
  let port-point(point) = blocks.port(nodes.at(point.node), point.side)
  let junctions = (:)
  for item in data.at("junctions", default: ()) {
    let pt = if "colTrack" in item or "rowTrack" in item {
      assert(grid != none, message: "Junction uses track but flowchart has no grid section")
      let x = if "colTrack" in item { (grid.col-track)(item.colTrack) }
        else if "anchor" in item { port-point(item.anchor).at(0) }
        else { item.position.x * 1mm }
      let y = if "rowTrack" in item { (grid.row-track)(item.rowTrack) }
        else if "anchor" in item { port-point(item.anchor).at(1) }
        else { item.position.y * 1mm }
      (x + item.at("dx", default: 0) * 1mm, y + item.at("dy", default: 0) * 1mm)
    } else {
      let anchor = if "anchor" in item { port-point(item.anchor) } else { (0mm, 0mm) }
      (anchor.at(0) + item.position.x * 1mm, anchor.at(1) + item.position.y * 1mm)
    }
    junctions.insert(item.id, pt)
  }
  let route-point(point) = {
    if "junction" in point { junctions.at(point.junction) }
    else if "node" in point { port-point(point) }
    else if "colTrack" in point or "rowTrack" in point {
      assert(grid != none, message: "Route point uses track but flowchart has no grid section")
      let x = if "colTrack" in point { (grid.col-track)(point.colTrack) }
        else if "alignX" in point { nodes.at(point.alignX).x }
        else { point.at("x", default: 0) * 1mm }
      let y = if "rowTrack" in point { (grid.row-track)(point.rowTrack) }
        else if "alignY" in point { nodes.at(point.alignY).y }
        else { point.at("y", default: 0) * 1mm }
      (x + point.at("dx", default: 0) * 1mm, y + point.at("dy", default: 0) * 1mm)
    } else {
      let x = if "alignX" in point { nodes.at(point.alignX).x } else { 0mm }
      let y = if "alignY" in point { nodes.at(point.alignY).y } else { 0mm }
      (x + point.x * 1mm, y + point.y * 1mm)
    }
  }
  let route-geometry(points) = {
    let result = (route-point(points.first()),)
    for index in range(1, points.len()) {
      let previous = points.at(index - 1)
      let next = points.at(index)
      let a = route-point(previous)
      let b = route-point(next)
      if a.at(0) != b.at(0) and a.at(1) != b.at(1) {
        if "node" in previous and "node" in next {
          let from-vertical = previous.side in ("top", "bottom")
          let to-vertical = next.side in ("top", "bottom")
          if from-vertical == to-vertical {
            let middle = if from-vertical { (a.at(1) + b.at(1)) / 2 } else { (a.at(0) + b.at(0)) / 2 }
            let first = if from-vertical { (a.at(0), middle) } else { (middle, a.at(1)) }
            let second = if from-vertical { (b.at(0), middle) } else { (middle, b.at(1)) }
            if result.last() != first { result.push(first) }
            if result.last() != second { result.push(second) }
            if result.last() != b { result.push(b) }
            continue
          }
        }
        let vertical = if "node" in previous { previous.side in ("top", "bottom") }
          else if "node" in next { next.side in ("left", "right") } else { true }
        let elbow = if vertical { (a.at(0), b.at(1)) } else { (b.at(0), a.at(1)) }
        if result.last() != elbow { result.push(elbow) }
      }
      if result.last() != b { result.push(b) }
    }
    result
  }
  let items = data.nodes.map(item => nodes.at(item.id))
  for item in data.routes {
    let points = route-geometry(item.points)
    assert(points.len() >= 2, message: "Connection " + item.id + " has coincident points")
    items.push(blocks.route(..points, arrow: item.arrow))
  }
  for item in data.labels {
    let anchor = if "anchor" in item { route-point(item.anchor) } else { (0mm, 0mm) }
    items.push(blocks.label(
      anchor.at(0) + item.position.x * 1mm,
      anchor.at(1) + item.position.y * 1mm,
      content(item.text),
      width: item.width * 1mm,
    ))
  }
  for item in data.comments {
    if "leader" in item {
      let (cx, cy) = resolve-xy(item)
      let pts = route-geometry(item.leader)
      items.push(blocks.leader(..pts))
      items.push(blocks.comment(
        cx, cy,
        content(item.text),
        width: item.width * 1mm,
        height: item.height * 1mm,
        side: item.side,
      ))
    } else {
      items += blocks.attached-comment(
        nodes.at(item.node),
        content(item.text),
        side: item.side,
        gap: item.gap * 1mm,
        width: item.width * 1mm,
        height: item.height * 1mm,
      )
    }
  }
  let (w, h) = if grid != none and "cols" in grid-cfg and "rows" in grid-cfg {
    (grid.size)(grid-cfg.cols, grid-cfg.rows)
  } else {
    (data.canvas.width * 1mm, data.canvas.height * 1mm)
  }
  set text(hyphenate: false)
  blocks.scheme(
    width: w,
    height: h,
    font: data.canvas.at("font", default: "GOST type A"),
    text-size: data.canvas.textSize * 1pt,
    zone-size: if "zoneSize" in data.canvas { data.canvas.zoneSize * 1pt } else { auto },
    stroke: data.canvas.at("stroke", default: 0.45) * 1pt,
    arrow-size: data.canvas.at("arrowSize", default: 2.2) * 1mm,
    debug: debug,
    grid-step: if grid-cfg != none { (grid-cfg.colStep * 1mm, grid-cfg.rowStep * 1mm) } else { none },
    ..items,
  )
}
