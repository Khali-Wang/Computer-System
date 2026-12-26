// Device-side implementation for the course Ascend C MatMul exercise.
// Requires the CANN matmul library and its TCubeTiling representation.
#include "kernel_operator.h"
#include "lib/matrix/matmul/matmul.h"

using namespace AscendC;
using namespace matmul;

extern "C" __global__ __aicore__ void matmul_custom(
    GM_ADDR a, GM_ADDR b, GM_ADDR c, GM_ADDR bias, GM_ADDR tilingGm)
{
    if (g_coreType == AIV) {
        return;
    }
    using A_T = half;
    using B_T = half;
    using C_T = float;
    using BiasT = float;

    TPipe que;
    TCubeTiling tiling;
    auto src = reinterpret_cast<__gm__ uint32_t*>(tilingGm);
    auto dst = reinterpret_cast<uint32_t*>(&tiling);
    for (uint32_t i = 0; i < sizeof(tiling) / sizeof(*dst); ++i) {
        dst[i] = src[i];
    }

    if (GetBlockIdx() >= tiling.usedCoreNum) {
        return;
    }

    GlobalTensor<A_T> aGlobal;
    GlobalTensor<B_T> bGlobal;
    GlobalTensor<C_T> cGlobal;
    GlobalTensor<BiasT> biasGlobal;

    aGlobal.SetGlobalBuffer(reinterpret_cast<__gm__ A_T*>(a), tiling.M * tiling.Ka);
    bGlobal.SetGlobalBuffer(reinterpret_cast<__gm__ B_T*>(b), tiling.Kb * tiling.N);
    cGlobal.SetGlobalBuffer(reinterpret_cast<__gm__ C_T*>(c), tiling.M * tiling.N);
    biasGlobal.SetGlobalBuffer(reinterpret_cast<__gm__ C_T*>(bias), 1 * tiling.N);

    // The launch grid is column-major in tiles. Bias is indexed by output column.
    const int rows = (tiling.M + tiling.singleCoreM - 1) / tiling.singleCoreM;
    const int row = (GetBlockIdx() % rows) * tiling.singleCoreM;
    const int col = (GetBlockIdx() / rows) * tiling.singleCoreN;
    auto gmA = aGlobal[row * tiling.Ka];
    auto gmB = bGlobal[col];
    auto gmC = cGlobal[row * tiling.N + col];
    auto gmBias = biasGlobal[col];

    typedef MatmulType<AscendC::TPosition::GM, CubeFormat::ND, A_T> aType;
    typedef MatmulType<AscendC::TPosition::GM, CubeFormat::ND, B_T> bType;
    typedef MatmulType<AscendC::TPosition::GM, CubeFormat::ND, C_T> cType;
    typedef MatmulType<AscendC::TPosition::GM, CubeFormat::ND, BiasT> biasType;
    MatmulImpl<aType, bType, cType, biasType> mm;
    mm.SetSubBlockIdx(0);
    mm.Init(&tiling, &que);

    mm.SetTensorA(gmA);
    mm.SetTensorB(gmB);
    mm.SetBias(gmBias);
    mm.IterateAll(gmC);
    mm.End();
}
