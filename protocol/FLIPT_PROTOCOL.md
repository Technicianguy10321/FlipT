---

# FlipT Secure Transport v1

FlipT treats USB as an untrusted transport.

A USB cable may contain a passive data logger. A computer may also be compromised. Therefore, FlipT must not send wallet commands, addresses, xpubs, transaction details, or signed transactions in plaintext after pairing.

## Allowed plaintext messages

Only these are allowed before encryption:

- HELLO
- HELLO_ACK
- public X25519 handshake keys
- random nonces
- protocol version

## Forbidden plaintext messages

These must be encrypted:

- GET_INFO
- GET_ADDRESS
- GET_XPUB
- SIGN_TX
- SIGN_MESSAGE
- VERIFY_ADDRESS
- LOCK_DEVICE
- UNLOCK_DEVICE
- WIPE_DEVICE
- wallet metadata
- addresses
- xpubs
- transaction details
- signed transaction responses

## Handshake

PC sends:

```json
{
  "cmd": "HELLO",
  "proto": "FLIPT_SECURE_V1",
  "client_pub": "...",
  "client_nonce": "..."
}
