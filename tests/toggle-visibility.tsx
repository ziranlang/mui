import { ToggleButton } from "../material";

for (const when of [true, false]) {
  const button = ToggleButton({ value: "fullscreen", when }) as unknown as {
    props: { when?: boolean };
  };
  if (button.props.when !== when) {
    throw new Error("ToggleButton lost its visibility");
  }
}
