# s100_sdk_mini — S100 SDK 最小剥离集（~28M，原树 3.1G）

从完整 S100 SDK 剥离出的、构建 HV Toolkit S100 (MIPI) 目标所需的全部内容。
目录相对布局与原 SDK 完全一致，CMake 的
`EXISTS $ENV{S100_SYSROOT}/../../../hobot-spdev` 探针不变。

## 用法

```bash
cd s100_sdk_mini
export S100_SYSROOT="$PWD/source/hobot-multimedia/debian/usr"
cd ../shimetapi_Hybrid_vision_toolkit
./run.sh build s100
```

## 内容清单

| 子树 | 来源 | 用途 |
|---|---|---|
| `source/hobot-multimedia-dev/usr/hobot/include` (23M) | 头文件全套 hb_*/hbn_* | MIPI 后端编译 |
| `source/hobot-multimedia-dev/usr/include` (1.5M) | 补充系统头 | 同上 |
| `source/hobot-multimedia-samples/debian/app/multimedia_samples/utils` (24K) | `common_utils.{c,h}` | 编入 shimetapi_hv |
| `source/hobot-spdev/src/utils` (928K) | `vp_sensors.h` 等 | sensor 配置编译 |
| `source/hobot-spdev/src/vp_sensors` (248K) | 全部 sensor 配置 .c（含 apx003cc） | 编入 shimetapi_hv |
| `source/hobot-multimedia/debian/usr/hobot/lib` (3.5M) | libcam/vpf/hbmem/alog/gdcbin + symlink 链 | 链接 |

## 重新生成

```bash
# 在 s100_sdk_mini 仓库根目录执行；SDK 指向本地安装的完整 S100 SDK。
SDK="${SDK:?set SDK to the full S100 SDK root}"
MINI="$PWD"
mkdir -p $MINI/source
for d in \
  hobot-multimedia-dev/usr/hobot/include \
  hobot-multimedia-dev/usr/include \
  hobot-multimedia-samples/debian/app/multimedia_samples/utils \
  hobot-spdev/src/utils \
  hobot-spdev/src/vp_sensors; do
  install -d "$MINI/source/$d"
  cp -a "$SDK/source/$d/." "$MINI/source/$d/"
done
install -d $MINI/source/hobot-multimedia/debian/usr/hobot/lib
cd $SDK/source/hobot-multimedia/debian/usr/hobot/lib
for lib in cam vpf hbmem alog gdcbin; do
  cp -a lib${lib}.so lib${lib}.so.* $MINI/source/hobot-multimedia/debian/usr/hobot/lib/
done
```

## 注意

- `vp_sensors/apx003cc` 在发布树中已是预编译配置模块（真源码在
  `s100_sdk/apx003cc_closed_src`，vendor 对外发布时排除）。
- `libcjson.so.1` 不在本集（原树也没有）：靠 `-Wl,--allow-shlib-undefined` 板端运行时解析。
- Python 交叉绑定所需 `python3.x/Python.h` 不在本集（原树也没有）：另设
  `PYTHON_TARGET_ROOT` 指向板卡 rootfs。
- `libgdcbin` 是 libvpf 的 NEEDED 传递依赖，虽然 CMake 不显式链它，带上以防链接器
  解析实文件时缺环。
