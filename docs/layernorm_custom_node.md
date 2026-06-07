# LayerNorm Custom Node

This is a temporary firmware-side path for LayerNorm bring-up while `libnpu.a`
does not dispatch `LayerNormNode` opcode `44`.

## Opcode

Use customized node opcode `10004`.

## Parameters

The customized node parameter buffer is read in this order:

| Offset | Type | Name | Description |
| --- | --- | --- | --- |
| 0 | `int64` | `axis` | Supported values: `-1`, `1`, `2`, `3`; all map to last-dimension LayerNorm for bring-up. |
| 8 | `float` | `epsilon` | If `<= 0`, firmware falls back to `1e-5`. |
| 12 | `uint32` | `has_scale` | Non-zero means input node 1 is scale/gamma. |
| 16 | `uint32` | `has_bias` | Non-zero means bias/beta is present. |

## Inputs

Input node 0 is the activation tensor in firmware CHW order.

If `has_scale != 0`, input node 1 is scale/gamma. It can be the same shape as
input node 0 or broadcastable with dimensions of `1`.

If `has_bias != 0`, bias/beta is:

- input node 2 when scale is present
- input node 1 when scale is absent

Bias follows the same broadcast rule as scale.

## Formula

For the current ViT-style case, LayerNorm is computed over `w` for each `(c, h)`:

```c
mean = sum(x[c][h][w]) / W;
var = sum((x[c][h][w] - mean)^2) / W;
y = (x - mean) / sqrt(var + epsilon) * scale + bias;
```

## Next Step

The formal path should add opcode `44` dispatch inside `libnpu` and call a
CPU_FLOAT LayerNorm implementation directly. This custom-node path is only for
firmware/debug bring-up.
