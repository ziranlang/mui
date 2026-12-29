export { colors } from "./swatches";
import { mui_emphasize } from "./manipulate.c";

export {
  unstable_toUnitless,
  decomposeColor,
  recomposeColor,
  hexToRgb,
  rgbToHex,
  hslToRgb,
  getLuminance,
  getContrastRatio,
  alpha,
  lighten,
  darken
} from "./manipulate.c";
export const emphasize = mui_emphasize as (color: string, amount?: number) => string;
