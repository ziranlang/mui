// Import the MIT CSS-in-JS declarations, never reference probe output.
// Class selectors resolve against this module's utility maps at run time.
import { readFileSync, writeFileSync } from "node:fs";
import { createRequire } from "node:module";
import { dirname, join } from "node:path";
import assert from "node:assert/strict";
import ts from "typescript";

const dir = dirname(createRequire(import.meta.url).resolve("@mui/material"));
const read = (file) => readFileSync(join(dir, file), "utf8");
assert.equal(JSON.parse(read("package.json")).version, "9.6.0");
const notice = `// Generated from MUI 9.6.0 style declarations by tests/generate-theme-rules.mjs\n/*\n${read("LICENSE")}\n*/\n`;
const classes = (s) =>
  `import {${[...s.matchAll(/^import (\w+Classes) from/gm)].map((m) => m[1]).join(",")}} from './classes';\n`;
const save = (name, source) =>
  writeFileSync(new URL("../" + name + ".ts", import.meta.url), notice + source);
const high = read("styles/enhanceHighContrast.mjs");
const file = ts.createSourceFile("contrast.js", high, ts.ScriptTarget.Latest, true);
let contrast =
  classes(high) +
  high.slice(high.indexOf("const defaultHcTokens"), high.indexOf("/**")) +
  "export function contrastRules(tokens:any){\n" +
  high.slice(high.indexOf("  const hcTokens"), high.indexOf("  const theme =")) +
  "return [\n";

function collect(node) {
  if (ts.isArrayLiteralExpression(node) && node.elements.length === 2) {
    const m = node.elements[0]
      .getText()
      .match(/^c\?\.(\w+)\?\.styleOverrides\?\.(\w+)$/);
    if (m) {
      contrast += `["${m[1]}","${m[2]}",${node.elements[1].getText()}],\n`;
    }
  }
  ts.forEachChild(node, collect);
}

collect(file);
assert.equal(contrast.split('["Mui').length - 1, high.match(/\[c\?\./g).length);
save("contrast-rules", contrast.replaceAll("}) => ({", "}:any) => ({") + "];}\n");
// Keep the CSS expressions and selectors as declarative bindings. The C adapter
// owns the keyed scale, variant stacking, and existing default precedence.
const density = read("styles/enhanceDensity.mjs");
const body = density
  .slice(density.indexOf("function emitComponentDensity"))
  .replace(
    "function emitComponentDensity(enhanced)",
    "export function emitComponentDensity(enhanced:any)"
  )
  .replaceAll(
    "addStyleOverride(enhanced.components,",
    "mui_density_slot(enhanced.components,"
  )
  .replaceAll(
    "addDefaultProps(enhanced.components,",
    "mui_density_defaults(enhanced.components,"
  )
  .replaceAll("}) =>", "}:any) =>")
  .replace("= contentTop =>", "= (contentTop:string) =>")
  .replace("= pad =>", "= (pad:string) =>");
save(
  "density-rules",
  classes(density) +
    `import {mui_density_slot,mui_density_defaults} from './density.c';\n` +
    body
);
