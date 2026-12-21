import { mui_snackbar } from "./snackbar.c";

import "../ui/popover";
import "./snackbar.css";

import type { Element } from "ziran";

interface SnackbarProps {
  id: string;
  open: () => boolean;
  message: () => string;
  /** Without it, the toast stays dismissed until `open` turns false or the
   * message changes. */
  onClose?: () => void;
  /** Milliseconds before the toast closes itself; 0 waits for a dismissal. */
  autoHideDuration?: number;
  /** Accessible name of the × button. */
  closeLabel?: string | (() => string);
  action?: () => string;
  /** Runs before the toast closes. */
  onAction?: () => void;
}

export const Snackbar = mui_snackbar as (props: SnackbarProps) => Element;
