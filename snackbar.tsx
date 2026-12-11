import { mui_snackbar } from "./snackbar.c";

import "../ui/popover";

import type { Element } from "ziran";

interface SnackbarProps {
  id: string;
  open: () => boolean;
  message: () => string;
  onClose: () => void;
  autoHideDuration?: number;
  action?: () => string;
}

export const Snackbar = mui_snackbar as (props: SnackbarProps) => Element;
