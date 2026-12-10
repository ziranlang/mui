import { native } from "ziran";

import type { Element } from "ziran";

interface SwitchProps {
  id: string;
  label: () => string;
  checked: () => boolean;
  disabled?: () => boolean;
  onChange: (checked: boolean) => void;
}

export const Switch: (props: SwitchProps) => Element = native("mui.Switch");
