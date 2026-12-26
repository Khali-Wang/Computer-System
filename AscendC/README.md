# Ascend C operator exercises

| Operator | Code | Data |
| --- | --- | --- |
| [Swish](Swish/) | Host registration, tiling and kernel | Float32 input, shape 8 × 200 × 1024 |
| [MSELoss](MSELoss/) | Host registration, tiling and kernel | Two float16 arrays, shape 8 × 2048. The reference computes elementwise squared error before reduction. |
| [MatMul](MatMul/) | [Host tiling](MatMul/custom_tiling/main.cpp) and [device code](MatMul/matmul_custom.cpp) | A 512 × 512 matrix times a 512 × 1024 matrix with column bias |

For Swish or MSELoss, run the following from the operator folder with Python 3 and NumPy installed. The scripts generate local binary inputs and expected outputs.

```sh
mkdir -p input output
python3 gen_data.py
```

Use the corresponding JSON operator description with a matching CANN development environment. Place the host and kernel files in the generated operator project. MatMul uses a separate tiling program and needs a launch harness. The device code uses the course kernel body with a compact tiling reader and column-relative bias indexing.

The accelerator SDK, generated projects, launchers and simulator outputs are external. Hardware execution has not been verified in this snapshot.
