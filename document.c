#include "mui.h"

/* Nodes from other realms retain their document and browsing context. */
zx_value ownerDocument(zx_value node) {
  if (zxv_truth(node)) {
    zx_value doc = u_get(node, "ownerDocument");
    if (zxv_truth(doc)) {
      return doc;
    }
  }
  return zxv_call0(zxv_native("html.document"));
}

zx_value ownerWindow(zx_value node) {
  zx_value view = u_get(ownerDocument(node), "defaultView");
  return zxv_truth(view) ? view : u_get(ownerDocument(zxv_null()), "defaultView");
}

zx_value getActiveElement(zx_value doc) {
  zx_value element = u_get(doc, "activeElement");
  while (zxv_truth(element)) {
    zx_value root = u_get(element, "shadowRoot");
    if (!zxv_truth(root)) {
      break;
    }
    zx_value child = u_get(root, "activeElement");
    if (!zxv_truth(child)) {
      break;
    }
    element = child;
  }
  return element;
}
