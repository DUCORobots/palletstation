export const wrapperHandshakePacket = (id: string) => {
  const packet = {
    id: 0,
    task: 'Handshake',
    block: false,
    req: {
      uuid: id
    },
    ret: true
  }
  return JSON.stringify(packet)
}
