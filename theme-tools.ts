import { mui_responsive_fonts, mui_scrollbar } from "./theme-tools.c";

export {
  unstable_createBreakpoints,
  private_createTypography,
  adaptV4Theme
} from "./theme-tools.c";
export const darkScrollbar = mui_scrollbar as (options?: {
  track: string;
  thumb: string;
  active: string;
}) => Record<string, unknown>;
import { mui_scheme, mui_material_theme } from "./theme-tools.c";
import {
  unstable_toUnitless,
  colors,
  alpha,
  lighten,
  darken,
  getContrastRatio
} from "./manipulate";
import { createTransitions, private_createMixins } from "./props";
import { unstable_getUnit, getOverlayAlpha } from "./helpers";

const themeApi = {
  colors,
  alpha,
  lighten,
  darken,
  ratio: getContrastRatio,
  mixins: private_createMixins,
  transitions: createTransitions,
  overlay: getOverlayAlpha
};

export function createColorScheme(options: unknown) {
  return mui_scheme(options, themeApi);
}

export function createTheme(...args: any[]) {
  return mui_material_theme(args, themeApi, 0, 0);
}

export function unstable_createMuiStrictModeTheme(...args: any[]) {
  return mui_material_theme(args, themeApi, 0, 1);
}

export function extendTheme(...args: any[]) {
  return mui_material_theme(args, themeApi, 1, 0);
}

export const experimental_extendTheme = extendTheme;

export function responsiveFontSizes(theme: any, options?: any) {
  return mui_responsive_fonts(theme, options, unstable_toUnitless, unstable_getUnit);
}

import { contrastRules } from "./contrast-rules";
import { mui_contrast_rules } from "./theme-tools.c";

export { private_applyChildrenFocusVisible } from "./theme-tools.c";

export function enhanceHighContrast(theme: any, tokens?: Record<string, string>) {
  return mui_contrast_rules(theme, contrastRules(tokens));
}

import { emitComponentDensity } from "./density-rules";
import { mui_density } from "./density.c";

export function unstable_enhanceDensity(theme: any, options?: any) {
  return mui_density(theme, options, emitComponentDensity);
}
