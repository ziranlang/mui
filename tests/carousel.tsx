import type { Element } from "ziran";
import { Carousel, carouselState } from "../carousel";

interface Part {
  props: { onFrame?: () => boolean };
  children: unknown[];
}

let drawn: number[] = [];
let kind = "one";
let index = 0;
const state = carouselState();
const carousel = Carousel({
  id: "cards",
  state,
  label: () => "Cards",
  previousLabel: () => "Previous",
  nextLabel: () => "Next",
  index: () => index,
  count: () => 4,
  scope: () => kind,
  onChange: () => {},
  render: (slide): Element => {
    drawn.push(slide);
    return <p>{slide}</p>;
  }
}) as unknown as Part;
const stage = (carousel.children[0] as Part[])[0];
const scene = stage.children[0] as () => Part[];

/** Draw the stage and compare the slides it asked for. */
function draw(expected: string, what: string): Part[] {
  drawn = [];
  const slides = scene();
  if (slides.length !== 3 || drawn.join() !== expected) {
    throw new Error(`${what}: ${slides.length} slides, drew ${drawn.join()}`);
  }
  return slides;
}

function join(slides: Part[], what: string): void {
  const frame = slides[0].props.onFrame;
  if (!frame || !frame() || frame()) {
    throw new Error(`${what}: the neighbors must join exactly once`);
  }
}

join(draw("0", "first picture"), "first picture");
if (draw("3,0,1", "next picture")[0].props.onFrame) {
  throw new Error("a complete carousel must not ask for frames");
}
index = 1;
draw("0,1,2", "next slide");
kind = "two";
join(draw("1", "other content"), "other content");
draw("0,1,2", "other content, next picture");
console.log("PASS carousel shows the visible slide first");
