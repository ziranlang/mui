import { mui_scrollbar } from "./theme-tools.c";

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
import { mui_scheme, mui_create_theme } from "./theme-tools.c";
import { colors, alpha, lighten, darken, getContrastRatio } from "./manipulate";
import { createTransitions, private_createMixins } from "./props";
import { getOverlayAlpha } from "./helpers";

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
  return mui_create_theme(args, themeApi, 0, 0);
}

export function unstable_createMuiStrictModeTheme(...args: any[]) {
  return mui_create_theme(args, themeApi, 0, 1);
}

export function extendTheme(...args: any[]) {
  return mui_create_theme(args, themeApi, 1, 0);
}

export const experimental_extendTheme = extendTheme;
