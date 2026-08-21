# x5_sdk_mini

X5 RDK 的最小构建集，用于构建 ShiMetaPi Hybrid Vision Toolkit 的 X5 MIPI 后端。
目录布局保持与完整 `RDK_X5` 一致，因此可直接作为 `X5_SDK_ROOT` 使用。

## Usage

```bash
cd shimetapi_Hybrid_vision_toolkit
export X5_SDK_ROOT="$(realpath ../x5_sdk_mini)"
./run.sh build x5
```

当 `../x5_sdk_mini` 存在时，Toolkit 会自动选择它；也可用 `X5_SDK_ROOT` 指向其他完整或最小 X5 SDK。

## Included Content

| Path | Purpose |
| --- | --- |
| `source/hobot-multimedia-dev/usr/hobot/include` | X5 MIPI API headers |
| `source/hobot-multimedia-dev/usr/include` | Supplemental platform headers |
| `source/hobot-multimedia-samples/debian/app/multimedia_samples/utils` | `common_utils` implementation and header |
| `source/hobot-spdev/src/utils` | `vp_sensors` dependencies including cJSON |
| `source/hobot-spdev/src/vp_sensors` | X5 sensor registry and all sensor configurations, including APX003CC |
| `source/hobot-multimedia/debian/usr/hobot/lib` | Link-time libraries: cam, vpf, hbmem, alog, gdcbin, and cjson |

The X5 sensor registry uses a fixed list order. All sensor configuration sources are retained so existing sensor indexes and MIPI-HVS mode selection continue to work.

## Regenerate

Run from this repository root with `X5_SDK_ROOT` pointing to a complete RDK_X5 source tree:

```bash
X5_SDK_ROOT="${X5_SDK_ROOT:?set X5_SDK_ROOT to the complete RDK_X5 root}"
for path in \
  hobot-multimedia-dev/usr/hobot/include \
  hobot-multimedia-dev/usr/include \
  hobot-multimedia-samples/debian/app/multimedia_samples/utils \
  hobot-spdev/src/utils \
  hobot-spdev/src/vp_sensors; do
  install -d "source/$path"
  cp -a "$X5_SDK_ROOT/source/$path/." "source/$path/"
done
install -d source/hobot-multimedia/debian/usr/hobot/lib
for lib in cam vpf hbmem alog gdcbin cjson; do
  cp -a "$X5_SDK_ROOT/source/hobot-multimedia/debian/usr/hobot/lib/lib${lib}.so"* \
    source/hobot-multimedia/debian/usr/hobot/lib/
done
```

The platform libraries are only needed to link on the host. The X5 board supplies their runtime counterparts.
