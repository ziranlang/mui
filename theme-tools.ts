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
