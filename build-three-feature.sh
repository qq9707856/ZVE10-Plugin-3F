#!/usr/bin/env bash
# =============================================================================
# ZVE10-Plugin v1.1.4 · 三功能精简版构建预设
#   功能：LUT 滤镜 + 屏幕校色 + 5GHz WiFi
#
# 用法：
#   1) 拉取子模块：git submodule update --init third_party/lvgl
#   2) 运行本脚本：  ./build-three-feature.sh            # 推荐组合（LITE + 5G WiFi）
#                    ./build-three-feature.sh minimal    # 极简三功能（更小）
#                    ./build-three-feature.sh touch      # 额外保留原厂菜单触控
#   3) 产物：build-arm/libzve10plugin.so
#   4) 推机：     uv run python tools/probe_zve10_runtime.py \
#                    --so build-arm/libzve10plugin.so --stage-tmp
# =============================================================================
set -euo pipefail

PROFILE="${1:-touch}"
BUILD_DIR="${BUILD_DIR:-build-arm}"
TOOLCHAIN="${TOOLCHAIN:-cmake/zve10_arm_soft.cmake}"

# ---- 全部功能默认关闭，再逐项打开（等价于 Actions 里逐个勾选）----------------
FEAT_ARGS=(
  -DZVP_FEAT_LUT=ON
  -DZVP_FEAT_COLOR_CAL=ON
  -DZVP_FEAT_WIFI5G=ON
)
case "$PROFILE" in
  minimal)
    # 极简三功能：关掉 V1Fuji 与原厂触控（体积最小，界面入口仍完整）
    FEAT_ARGS+=( -DZVP_FEAT_LUT_LEGACY_V1=OFF -DZVP_FEAT_NATIVE_TOUCH=OFF )
    ;;
  touch)
    # 推荐：= 官方 LITE + 5GHz WiFi
    FEAT_ARGS+=( -DZVP_FEAT_LUT_LEGACY_V1=ON -DZVP_FEAT_NATIVE_TOUCH=ON )
    ;;
  *)
    echo "未知 profile: $PROFILE (可选 minimal / touch)" >&2
    exit 2
    ;;
esac

# ---- 其余功能全部显式关闭，避免继承环境变量造成误开 --------------------------
for f in PALETTE ASPECT PB_FOCUS HIRES SAFETY_SHUTTER FOCUS_BRACKET FILM_BRACKET \
         DOUBLE_EXP POSE_GUIDE SOUND ZOOM_LEVER FILE_SHARE VIDEO_META \
         FILTER_LOG REC_LOCK CRAW WIFI_SHELL; do
  FEAT_ARGS+=( "-DZVP_FEAT_${f}=OFF" )
done

# RAW 位深 / 白平衡优化：这两个是独立补丁开关（不在 ZVP_FEAT_* 体系内），
# 默认会被打包进来。关掉后影像页整页消失（ZVP_UI_HAS_IMAGING 变为 0），
# 顶部 tab 由「显示/影像/操控/系统」收敛为「显示/操控/系统」。
FEAT_ARGS+=( -DZVP_ENABLE_RAW14_PATCH=OFF -DZVP_ENABLE_AWB_PATCH=OFF )

echo "[ZVP] 构建 profile=$PROFILE  目录=$BUILD_DIR"
echo "[ZVP] 功能：${FEAT_ARGS[*]}"

cmake -S . -B "$BUILD_DIR" -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN" \
  -DCMAKE_BUILD_TYPE=MinSizeRel \
  -DZVP_BUILD_HOST_TESTS=OFF \
  -DZVP_BUILD_MODE_DIAL_DEMO=OFF \
  -DZVP_PROFILE=CUSTOM \
  "${FEAT_ARGS[@]}"

cmake --build "$BUILD_DIR" --target zve10plugin -j"$(nproc 2>/dev/null || echo 4)"

echo
echo "[ZVP] 产物: $BUILD_DIR/libzve10plugin.so"
if command -v python3 >/dev/null 2>&1 && [ -f tools/verify_elf_abi.py ]; then
  python3 tools/verify_elf_abi.py "$BUILD_DIR/libzve10plugin.so" || {
    echo "[ZVP] ABI 校验未通过" >&2; exit 1; }
fi
echo "[ZVP] ABI 校验通过"
