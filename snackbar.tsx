import { native } from "ziran";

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

export const Snackbar: (props: SnackbarProps) => Element = native("mui.Snackbar");
