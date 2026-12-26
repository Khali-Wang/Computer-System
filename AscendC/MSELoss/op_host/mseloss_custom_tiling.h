
#include "register/tilingdata_base.h"

namespace optiling {
BEGIN_TILING_DATA_DEF(MselossCustomTilingData)
  TILING_DATA_FIELD_DEF(uint32_t, totalLength);// 总计算数据量
  TILING_DATA_FIELD_DEF(uint32_t, tileNum); // 每个核上总计算数据分块个数
END_TILING_DATA_DEF;

REGISTER_TILING_DATA_CLASS(MselossCustom, MselossCustomTilingData)
}
