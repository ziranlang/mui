import { mui_compose_classes } from "./helpers.c";

export {
  getOffsetTop,
  getOffsetLeft,
  getOverlayAlpha,
  areEqualValues,
  isEmpty,
  unstable_getUnit,
  createStyles
} from "./helpers.c";
export const unstable_composeClasses = mui_compose_classes as (
  slots: Record<string, (string | false | null | undefined)[]>,
  resolve: (key: string) => string,
  overrides?: Record<string, string>
) => Record<string, string>;
export const THEME_ID = "$$material";
export const version = "9.6.0";
export const major = 9;
export const minor = 6;
export const patch = 0;
export const prerelease = undefined;
export const duration = {
  shortest: 150,
  shorter: 200,
  short: 250,
  standard: 300,
  complex: 375,
  enteringScreen: 225,
  leavingScreen: 195
};
export const easing = {
  easeInOut: "cubic-bezier(0.4, 0, 0.2, 1)",
  easeOut: "cubic-bezier(0.0, 0, 0.2, 1)",
  easeIn: "cubic-bezier(0.4, 0, 1, 1)",
  sharp: "cubic-bezier(0.4, 0, 0.6, 1)"
};
