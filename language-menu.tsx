import { signal } from "ziran";
import type { Element } from "ziran";
import { bounds, viewport } from "ziran/ui";
import { Icon } from "../icons/icon";
import { languageCodes, languageDirections, languageNames } from "../i18n/languages";
import { Menu } from "./menu";
import type { MenuItem } from "./menu";
import "./language-menu.css";

interface LanguageMenuProps {
  id: string;
  label: () => string;
  value: () => number;
  onChange: (index: number) => void;
  disabled?: () => boolean;
}

/** A shared language picker using the append-only, persisted locale indices. */
export function LanguageMenu(props: LanguageMenuProps): Element {
  const open = signal(false);

  function availableHeight(): number {
    const view = viewport(),
      anchor = bounds(`${props.id}-trigger`),
      room = anchor
        ? Math.max(anchor.y, view.height - anchor.y - anchor.height)
        : view.height;
    return Math.max(1, Math.min(384, room - 24));
  }

  return (
    <Menu
      id={props.id}
      className="mui-language-menu"
      triggerClassName="mui-icon-button"
      label={props.label}
      trigger={() => <Icon id={() => 13} size={22} label={() => ""} />}
      items={() =>
        languageNames.map((name, index): MenuItem => ({
          id: languageCodes[index],
          label: name,
          lang: languageCodes[index],
          dir: languageDirections[index],
          kind: "radio",
          checked: index === props.value()
        }))
      }
      open={() => open.value}
      onOpenChange={(value) => {
        open.value = value;
      }}
      onSelect={(code) => {
        for (let index = 0; index < languageCodes.length; index++) {
          if (languageCodes[index] === code) {
            props.onChange(index);
            return;
          }
        }
      }}
      disabled={props.disabled}
      placement="bottom-end"
      width={() => Math.max(1, Math.min(304, viewport().width - 16))}
      maxHeight={availableHeight}
    />
  );
}
