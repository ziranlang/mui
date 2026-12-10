import { native } from "ziran";

import type { Element } from "ziran";

interface SliderProps {
  id: string;
  label: () => string;
  value: () => string | number;
  onChange: (value: string) => void;
  onCommit?: (value: string) => void;
  disabled?: () => boolean;
  min?: number;
  max?: number;
  step?: number | "any";
  name?: string;
  className?: string;
  valueText?: () => string;
}

export const Slider: (props: SliderProps) => Element = native("mui.Slider");
