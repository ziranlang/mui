// Run from the SDK checkout with node modules/mui/tests/check-popper.mjs.
import assert from "node:assert/strict";
import fs from "node:fs";
import os from "node:os";
import path from "node:path";
import { components } from "../../../tests/coverage/components/run.ts";
import { cases } from "../../../tests/coverage/mui/cases.ts";

const probe = {
  feature: "Popper",
  id: "popper-change-anchor",
  imports: ["useState"],
  source: `function App() {
    const [second, setSecond] = useState(false);
    return <div>
      <button id="first" style={{position:'absolute', left:80, top:70}} onClick={()=>setSecond(false)}>First</button>
      <button id="second" style={{position:'absolute', left:320, top:180}} onClick={()=>setSecond(true)}>Second</button>
      <Popper id="probe" open placement="bottom-start" anchorEl={()=>document.querySelector(second ? '#second' : '#first')}><b>Tip</b></Popper>
    </div>;
  }`,
  steps: ["#second", "#first"],
  ready: ["#probe[data-popper-placement]"],
  read: (node) => {
    const tip = node.getBoundingClientRect();
    const anchor = ["first", "second"].find((id) => {
      const box = document.getElementById(id).getBoundingClientRect();
      return (
        box.width > 0 &&
        box.height > 0 &&
        Math.abs(box.left - tip.left) < 1 &&
        Math.abs(box.bottom - tip.top) < 1
      );
    });
    return [
      node.getAttribute("data-popper-placement"),
      anchor ?? `${tip.left},${tip.top}`
    ].join("/");
  },
  expected: ["bottom-start/first", "bottom-start/second", "bottom-start/first"]
};
const scratch = fs.mkdtempSync(path.join(os.tmpdir(), "mui-popper-"));
try {
  cases.splice(0, cases.length, probe);
  const inventory = JSON.parse(
    fs.readFileSync(
      new URL("../../../tests/coverage/mui/inventory.json", import.meta.url)
    )
  );
  const [row] = await components(inventory, scratch, process.env);
  console.log(row);
  assert.equal(row.status, "pass");
} finally {
  fs.rmSync(scratch, { recursive: true, force: true });
}
