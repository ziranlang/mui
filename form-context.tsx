import { component, createContext, useContext, useState } from "../react";
import type { Element } from "ziran";
import { useControlled, unstable_useId } from "./hooks";
import { mat_form_control, mat_radio_group } from "./material-forms.c";

const Control = /* @__PURE__ */ createContext<any>(undefined);
const Group = /* @__PURE__ */ createContext<any>(undefined);

export function useFormControl() {
  return useContext(Control);
}

export function useRadioGroup() {
  return useContext(Group);
}

export const controlScope = /* @__PURE__ */ component((props: any) => {
  const [focused, focus] = useState(false);
  const [filled, fill] = useState(false);
  const [adornedStart, setAdornedStart] = useState(false);
  const value = {
    adornedStart,
    setAdornedStart,
    filled,
    focused: !props.disabled && (props.focused ?? focused),
    disabled: props.disabled ?? false,
    required: props.required ?? false,
    error: props.error ?? false,
    fullWidth: props.fullWidth ?? false,
    hiddenLabel: props.hiddenLabel ?? false,
    color: props.color ?? "primary",
    size: props.size ?? "medium",
    variant: props.variant ?? "outlined",
    onFilled: () => fill(true),
    onEmpty: () => fill(false),
    onFocus: () => focus(true),
    onBlur: () => focus(false)
  };
  return (
    <Control.Provider value={value}>
      {mat_form_control(props) as Element}
    </Control.Provider>
  );
});
export const radioScope = /* @__PURE__ */ component((props: any) => {
  const [value, set] = useControlled({
    controlled: props.value,
    default: props.defaultValue,
    name: "RadioGroup"
  });
  const name = unstable_useId(props.name);
  function onChange(event: any) {
    set(event.target.value);
    if (props.onChange) {
      props.onChange(event, event.target.value);
    }
  }
  return (
    <Group.Provider value={{ name, value, onChange }}>
      {mat_radio_group({ ...props, name, value, onChange }) as Element}
    </Group.Provider>
  );
});
