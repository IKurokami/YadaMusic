// SPDX-License-Identifier: GPL-3.0-only
// Optional asset refresh, never run by CMake. Requires @resvg/resvg-js 2.6.2
// and a checkout of the Zed extension pinned in licenses/Material-Icon-Theme.txt.
// node src/plugins/studio_icons.cjs <path-to-material-icon-theme>
const fs = require('node:fs')
const path = require('node:path')
const { Resvg } = require('@resvg/resvg-js')
const theme = process.argv[2]
const names = [
  'file', 'cpp', 'h', 'hpp', 'lua',
  'json', 'markdown', 'readme', 'html', 'css',
  'javascript', 'image', 'folder-plugin-open', 'folder-src', 'folder-src-open',
  'folder-images', 'folder-images-open', 'folder-docs', 'folder-docs-open', 'folder-config',
  'folder-config-open', 'search', 'console', 'folder-open', 'folder',
]
// Render each icon independently so the original SVG IDs and styles stay local.
const cells = names.map((name, i) => {
  const svg = fs.readFileSync(path.join(theme, 'icons', name + '.svg'))
  const png = new Resvg(svg, { fitTo: { mode: 'width', value: 60 } }).render().asPng()
  return '<image x="' + (i % 5 * 64 + 2) + '" y="' + (Math.floor(i / 5) * 64 + 2)
    + '" width="60" height="60" xlink:href="data:image/png;base64,' + png.toString('base64') + '"/>'
})
const sheet = '<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="320" height="320">'
  + cells.join('') + '</svg>'
fs.writeFileSync(path.resolve(__dirname, '../../assets/studio-icons.png'), new Resvg(sheet).render().asPng())
