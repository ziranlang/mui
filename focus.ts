import { component, useId } from "../react";
import { mui_focus_trap } from "./focus.c";

export const Unstable_TrapFocus = component((props: any) =>
  mui_focus_trap(props, useId())
);
