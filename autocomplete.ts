import { useRef, useState } from "../react";
import { unstable_useId, useControlled } from "./hooks";
import { createFilterOptions } from "./options";
import { mui_group_options } from "./options.c";

const filter = /* @__PURE__ */ createFilterOptions<any>();

function label(option: any) {
  return option.label ?? option;
}

export function useAutocomplete(p: any) {
  const id = unstable_useId(p.id),
    multiple = !!p.multiple,
    getLabel = p.getOptionLabel ?? label;
  const [value, setValue] = useControlled<any>({
    controlled: p.value,
    default: p.defaultValue ?? (multiple ? [] : null),
    name: "useAutocomplete"
  });
  const display = (v: any) => (multiple || v == null ? "" : getLabel(v));
  const [inputValue, setText] = useControlled<string>({
    controlled: p.inputValue,
    default: display(value),
    name: "useAutocomplete"
  });
  const [open, setOpen] = useControlled<boolean>({
    controlled: p.open,
    default: false,
    name: "useAutocomplete"
  });
  const [anchorEl, setAnchorEl] = useState<any>(null),
    [focused, focus] = useState(false),
    [highlight, setHighlight] = useState(-1),
    [pristine, reset] = useState(true);
  const input = useRef<any>(null),
    popupOpen = open && !p.readOnly;
  const equals = p.isOptionEqualToValue ?? ((a: any, b: any) => a === b);
  const selected = (item: any) =>
    multiple
      ? value.some((v: any) => equals(item, v))
      : value != null && equals(item, value);
  const available = p.filterSelectedOptions
    ? p.options.filter((item: any) => !selected(item))
    : p.options;
  const items = popupOpen
    ? (p.filterOptions ?? filter)(available, {
        inputValue: pristine && inputValue === display(value) ? "" : inputValue,
        getOptionLabel: getLabel
      })
    : [];
  const expanded = popupOpen && items.length > 0;
  function toggle(e: any, next: boolean, reason: string) {
    if (open === next) {
      return;
    }
    setOpen(next);
    setHighlight(-1);
    if (next) {
      reset(true);
      p.onOpen?.(e);
    } else {
      p.onClose?.(e, reason);
    }
  }
  function text(e: any, next: string, reason: string) {
    if (next !== inputValue) {
      setText(next);
      p.onInputChange?.(e, next, reason);
    }
  }
  function clear(e: any) {
    text(e, "", "clear");
    const empty = multiple ? [] : null;
    setValue(empty);
    if (multiple ? value.length : value !== null) {
      p.onChange?.(e, empty, "clear");
    }
  }
  function choose(e: any, item: any) {
    if (p.getOptionDisabled?.(item)) {
      return;
    }
    const remove = multiple && selected(item);
    const next = multiple
      ? remove
        ? value.filter((v: any) => !equals(item, v))
        : [...value, item]
      : item;
    const reason = remove ? "removeOption" : "selectOption";
    setValue(next);
    text(e, display(next), reason);
    p.onChange?.(e, next, reason, { option: item });
    if (!p.disableCloseOnSelect) {
      toggle(e, false, reason);
    }
  }
  function onKeyDown(e: any) {
    if (e.key === "Escape") {
      toggle(e, false, "escape");
    } else if (e.key === "Enter" && highlight >= 0 && highlight < items.length) {
      choose(e, items[highlight]);
    } else if (e.key === "ArrowDown" || e.key === "ArrowUp") {
      toggle(e, true, "toggleInput");
      if (items.length) {
        setHighlight(
          e.key === "ArrowDown"
            ? (highlight + 1) % items.length
            : highlight <= 0
              ? items.length - 1
              : highlight - 1
        );
      }
    }
  }
  return {
    id,
    value,
    inputValue,
    focused,
    popupOpen,
    anchorEl,
    setAnchorEl,
    expanded: popupOpen && anchorEl,
    dirty: !!(
      (p.freeSolo && inputValue.length) ||
      (multiple ? value.length : value !== null)
    ),
    groupedOptions: mui_group_options(items, p.groupBy),
    getRootProps: (other: any = {}) => ({ ...other, onKeyDown }),
    getInputLabelProps: () => ({ id: id + "-label", htmlFor: id }),
    getInputProps: () => ({
      id,
      value: inputValue,
      ref: input,
      role: "combobox",
      disabled: !!p.disabled,
      autoComplete: "off",
      autoCapitalize: "none",
      spellCheck: "false",
      "aria-autocomplete": p.autoComplete ? "both" : "list",
      "aria-expanded": expanded,
      "aria-controls": expanded ? id + "-listbox" : undefined,
      "aria-activedescendant": popupOpen
        ? highlight < 0
          ? ""
          : id + "-option-" + highlight
        : null,
      onFocus: (e: any) => {
        focus(true);
        if (p.openOnFocus) {
          toggle(e, true, "focus");
        }
      },
      onBlur: (e: any) => {
        focus(false);
        toggle(e, false, "blur");
      },
      onChange: (e: any) => {
        const next = e.target.value;
        text(e, next, "input");
        toggle(e, true, "input");
        reset(false);
        if (!next && !multiple && !p.disableClearable) {
          clear(e);
        }
      }
    }),
    getClearProps: () => ({ tabIndex: -1, type: "button", onClick: clear }),
    getPopupIndicatorProps: () => ({
      tabIndex: -1,
      type: "button",
      onClick: (e: any) => toggle(e, !open, "toggleInput")
    }),
    getListboxProps: () => ({
      role: "listbox",
      id: id + "-listbox",
      "aria-labelledby": id + "-label"
    }),
    getOptionProps: ({ option, index }: any) => ({
      key: p.getOptionKey?.(option) ?? getLabel(option),
      role: "option",
      id: id + "-option-" + index,
      tabIndex: -1,
      "aria-disabled": p.getOptionDisabled?.(option) ?? false,
      "aria-selected": selected(option),
      "data-option-index": index,
      onMouseMove: () => setHighlight(index),
      onClick: (e: any) => choose(e, option)
    })
  };
}
