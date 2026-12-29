import { mui_menu } from "./menu.c";

import { Popover } from "../ui/popover";

import type { Element } from "ziran";

import type { KeyEvent } from "ziran";

import type { PopoverPlacement, PopoverProps } from "../ui/popover";

export interface MenuItem {
  id: string;
  label: string;
  disabled?: boolean;
  kind?: "action" | "checkbox" | "radio" | "separator";
  checked?: boolean;
  /** One letter of the label that runs the item in the open menu. */
  accessKey?: string;
  lang?: string;
  dir?: "ltr" | "rtl";
}

interface MenuProps {
  id: string;
  label: () => string;
  items: () => MenuItem[];
  open: () => boolean;
  onOpenChange: (open: boolean) => void;
  onSelect: (id: string) => void;
  disabled?: () => boolean;
  trigger?: () => Element;
  placement?: PopoverPlacement;
  width?: number | (() => number);
  maxHeight?: number | (() => number);
  className?: string;
  triggerClassName?: string;
}

const create = mui_menu as (
  props: MenuProps,
  popover: (props: PopoverProps) => Element
) => Element;

export function Menu(props: MenuProps): Element {
  return create(props, Popover);
}
