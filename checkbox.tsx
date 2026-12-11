import { mui_checkbox } from "./controls.c";

import type { Element } from "ziran";

import "./selection.css";

interface CheckboxProps {
  id: string;
  label: () => string;
  checked?: () => boolean;
  defaultChecked?: boolean;
  indeterminate?: () => boolean;
  disabled?: () => boolean;
  required?: boolean;
  onChange?: (checked: boolean) => void;
  name?: string;
  value?: string;
  className?: string;
}

export const Checkbox = mui_checkbox as (props: CheckboxProps) => Element;
