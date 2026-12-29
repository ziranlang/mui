import { component, useId } from "../react";
import { mui_focus_trap } from "./focus.c";

export const Unstable_TrapFocus = /* @__PURE__ */ component((props: any) =>
  mui_focus_trap(props, useId())
);
