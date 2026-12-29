import { duration, easing } from "./helpers";
import { mui_transitions } from "./props.c";

export {
  makeStyles,
  withStyles,
  withTheme,
  experimental_sx,
  capitalize,
  setRef,
  deprecatedPropType,
  requirePropFactory,
  unsupportedProp,
  private_excludeVariablesFromRoot,
  shouldSkipGeneratingVar,
  private_createMixins,
  mergeSlotProps
} from "./props.c";

export function createTransitions(options?: unknown) {
  return mui_transitions(options, duration, easing);
}
