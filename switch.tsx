import { mui_switch } from "./controls.c";

import type { Element } from "ziran";

interface SwitchProps {
  id: string;
  label: () => string;
  checked: () => boolean;
  disabled?: () => boolean;
  onChange: (checked: boolean) => void;
}

export const Switch = mui_switch as (props: SwitchProps) => Element;
