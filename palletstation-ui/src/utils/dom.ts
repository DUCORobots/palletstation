/**
 * 创建一个Element
 * @param tagName tag名
 * @param className class名
 * @param attributes 属性类表
 * @param parentNode 父节点
 * @returns 
 */
export function createElement(tagName: string,
                              className: string,
                              attributes: any,
                              parentNode: HTMLElement): HTMLElement {
  const elem = document.createElement(tagName);
  if (className) {
    setAttribute(elem, 'class', className);
  }
  if (attributes) {
    for (const key in attributes) {
      setAttribute(elem, key, attributes[key]);
    }
  }
  if (parentNode) {
    parentNode.appendChild(elem);
  }
  return elem;
}

/**
 * 为element设置属性及属性值
 * @param elem element
 * @param name 属性名
 * @param value 值
 */
export function setAttribute(elem: HTMLElement, name: string, value: any) {
  const attrNode = document.createAttribute(name);
  attrNode.value = value;
  elem.attributes.setNamedItem(attrNode);
}
