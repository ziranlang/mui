import { mui_radio_group } from "./controls.c";

import type { Element } from "ziran";

import "./selection.css";

export interface RadioOption {
  id: string;
  label: string;
  disabled?: boolean;
}

interface RadioGroupProps {
  id: string;
  label: () => string;
  items: () => RadioOption[];
  value: () => string;
  onChange: (value: string) => void;
  disabled?: () => boolean;
  required?: boolean;
  row?: boolean;
  name?: string;
  className?: string;
}

export const RadioGroup = mui_radio_group as (props: RadioGroupProps) => Element;
