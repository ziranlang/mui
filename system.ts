import { signal, print } from "ziran";
import { readSystemTheme } from "../theme/system";
import type { SystemTheme, SystemThemeResult } from "../theme/types";
import { createTheme } from "./theme";
import type { Theme, ThemeOptions } from "./theme";
import { contrastRatio, contrastText, mixColor } from "./colors";

function token(name: string, value: string): string {
  return "--mui-" + name + ":" + value + ";";
}

function font(value: string): string {
  // The host provides a family name (GTK/Android) or a CSS family list (web).
  let result = "";
  for (let i = 0; i < value.length; i++) {
    const ch = value.charAt(i);
    result += ch === ";" || ch === "{" || ch === "}" ? "" : ch;
  }
  return result;
}
/** Map the platform's semantic colors and control metrics to shared components. */
export function fromSystemTheme(
  system: SystemTheme,
  options: ThemeOptions = {}
): Theme | undefined {
  const base = createTheme({
    mode: options.mode === undefined ? system.mode : options.mode,
    palette: options.palette,
    spacing: options.spacing,
    radius: options.radius,
    buttonRadius: options.buttonRadius,
    density: options.density,
    typography: options.typography
  });
  if (!base) {
    return undefined;
  }
  if (options.mode !== undefined) {
    return base;
  }
  const c = system.colors,
    contrast = system.highContrast;
  let style =
    token("background", c.window) +
    token("surface", c.surface) +
    token("surface-container", c.surfaceContainer) +
    token("surface-raised", c.surfaceRaised);
  const m = system.metrics;
  style +=
    token("platform-button-height", m.buttonHeight + "px") +
    token("platform-field-height", m.fieldHeight + "px") +
    token(
      "platform-button-padding",
      m.buttonPaddingY + "px " + m.buttonPaddingX + "px"
    ) +
    token("platform-field-padding", m.fieldPaddingY + "px " + m.fieldPaddingX + "px");
  style +=
    token("text", c.text) +
    token("text-secondary", contrast ? c.text : mixColor(c.text, c.window, 0.25)) +
    token("text-disabled", c.disabledText);
  style +=
    token("field", c.field) +
    token("field-text", c.fieldText) +
    token("surface-text", c.surfaceText);
  style +=
    token("divider", c.border) +
    token("outline", c.border) +
    token("selected", c.selection) +
    token("on-selected", c.selectionText);
  style +=
    token("hover", mixColor(c.text, c.surface, 0.92)) +
    token("pressed", mixColor(c.text, c.surface, 0.84));
  style += token("disabled", c.surface) + token("on-disabled", c.disabledText);
  style +=
    token("font-family", font(system.fontFamily)) +
    token("font-size", system.fontSize + "px") +
    token("font-weight", String(system.fontWeight));
  style +=
    token("focus-width", contrast ? "3px" : "2px") +
    token("motion-duration", system.reducedMotion ? "0ms" : "150ms");
  const fontSizes = [11, 12, 13, 14, 15, 16, 18, 20, 22, 24, 28, 48];
  for (let i = 0; i < fontSizes.length; i++) {
    style += token(
      "font-" + fontSizes[i],
      (fontSizes[i] * system.fontSize) / 14 + "px"
    );
  }
  const names = [
    "h1",
    "h2",
    "h3",
    "h4",
    "h5",
    "h6",
    "subtitle1",
    "subtitle2",
    "body1",
    "body2",
    "button",
    "caption",
    "overline"
  ];
  const sizes = [96, 60, 48, 34, 24, 20, 16, 14, 16, 14, 14, 12, 12];
  for (let i = 0; i < names.length; i++) {
    style += token(names[i] + "-size", (sizes[i] * system.fontSize) / 14 + "px");
  }
  // These are platform semantic pairs. Preserve the toolkit's foreground for
  // accent/selection rather than guessing white from the dark/light flag.
  if (!options.palette || options.palette.primary === undefined) {
    const onAccent =
      contrastRatio(c.accent, c.accentText) >= 4.5
        ? c.accentText
        : contrastText(c.accent);
    style +=
      token("primary-main", c.accent) +
      token("primary-light", mixColor(c.accent, c.accentText, 0.15)) +
      token("primary-dark", mixColor(c.accent, c.accentText, 0.08));
    style +=
      token("primary-contrast", onAccent) +
      token("primary-hover", mixColor(c.accent, c.accentText, 0.08)) +
      token("primary-pressed", mixColor(c.accent, c.accentText, 0.16));
    style +=
      token("primary-container", c.selection) +
      token("primary-on-container", c.selectionText);
  }
  return {
    className:
      base.className +
      " mui-platform-" +
      system.source +
      (contrast ? " mui-high-contrast" : "") +
      (system.reducedMotion ? " mui-reduced-motion" : ""),
    style: style + base.style,
    spacing: base.spacing
  };
}
/** Attach frame to the theme scope. Polling only runs while the app is drawn. */
export function systemTheme(options: ThemeOptions = {}) {
  const result = signal<SystemThemeResult>(readSystemTheme());
  const theme = signal<Theme | undefined>(
    result.value.state === "ready"
      ? fromSystemTheme(result.value.theme, options)
      : undefined
  );
  let previous = JSON.stringify(result.value),
    last = -1;
  if (result.value.state === "error") {
    print("System appearance: " + result.value.error);
  }
  function frame(time: number): boolean {
    if (last >= 0 && time - last < 250 && time >= last) {
      return false;
    }
    last = time;
    const next = readSystemTheme(),
      serialized = JSON.stringify(next);
    if (serialized === previous) {
      return false;
    }
    previous = serialized;
    result.value = next;
    theme.value =
      next.state === "ready" ? fromSystemTheme(next.theme, options) : undefined;
    if (next.state === "error") {
      print("System appearance: " + next.error);
    }
    return true;
  }
  return {
    result,
    theme,
    frame,
    ready: () => theme.value !== undefined,
    className: () => (theme.value === undefined ? "mui" : theme.value.className),
    style: () => (theme.value === undefined ? "visibility:hidden" : theme.value.style)
  };
}
