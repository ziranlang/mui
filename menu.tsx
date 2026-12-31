import { Menu as createMenu } from "./menu.c";
import type { Element } from "ziran";
import type { PopoverPlacement } from "../ui/popover";

export interface MenuItem {
  id: string;
  label: string;
  disabled?: boolean;
  kind?: "action" | "checkbox" | "radio" | "separator";
  checked?: boolean;
  /** Display text only. The application owns shortcut dispatch. */
  accelerator?: string;
  hint?: string;
  /** Use unique command IDs throughout the tree. Only leaves fire onSelect. */
  submenu?: MenuItem[] | (() => MenuItem[]);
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
  /** Receives the hovered or focused command hint, or "" to clear it. */
  onHint?: (text: string) => void;
  disabled?: () => boolean;
  trigger?: () => Element;
  placement?: PopoverPlacement;
  width?: number | (() => number);
  maxHeight?: number | (() => number);
  className?: string;
  triggerClassName?: string;
}

export const Menu = createMenu as (props: MenuProps) => Element;
