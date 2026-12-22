import { contrastText, createPalette } from "../colors";

const dark = "rgba(0, 0, 0, 0.87)";

function check(value: unknown, expected: unknown, what: string): void {
  if (value !== expected) {
    throw new Error(`${what}: ${value}, expected ${expected}`);
  }
}

// Expected values of Material UI's getContrastText (contrastThreshold 3).
check(contrastText("#008678"), "#ffffff", "teal accent");
check(contrastText("#1976d2"), "#ffffff", "primary");
check(contrastText("#ed6c02"), "#ffffff", "warning");
check(contrastText("#90caf9"), dark, "dark theme primary");
check(contrastText("#ffa726"), dark, "dark theme warning");
check(contrastText("#ffffff"), dark, "white");
check(contrastText("#000"), "#ffffff", "black");
check(contrastText("teal"), "", "invalid color");
for (const mode of [false, true]) {
  const palette = createPalette("#008678", mode)!;
  check(palette.contrast, "#ffffff", "palette contrast");
  check(palette.onContainer, mode ? "#ffffff" : "#1d1f1f", "text on the container");
}
console.log("PASS Material UI contrast text");
