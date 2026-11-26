# 图标源由同文件几何坐标绘制；不是读取 SVG 的通用转换器，设计变动须同步 SVG 与本几何。
# 先高倍绘制透明 RGBA 再缩小以平滑边缘；直接运行会覆盖产品 ICO，不应在普通检查中执行。

"""按透明 SVG 盾牌生成 Windows 多尺寸图标；需要 Python 与 Pillow。"""
from pathlib import Path
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
SCALE = 8
ORIGIN = 6
CANVAS = 52


# 返回一张目标大小图像，不写文件；唯一写入放在 __main__，便于调用者预览。
def render(size):
    image = Image.new("RGBA", (CANVAS * SCALE, CANVAS * SCALE))
    draw = ImageDraw.Draw(image)

    # 把原始设计坐标转换为超采样画布坐标，所有子形状共用同一个原点。
    def box(rect):
        return tuple(round((n - ORIGIN) * SCALE) for n in rect)

    teal, white = "#117063", "#ffffff"
    # 从 SVG 曲线取样；盾牌外围保持透明，不绘制旧深色方框。
    shield = [(32, 10), (50, 17), (50, 34), (49, 40), (45, 46),
              (39, 51), (32, 56), (25, 51), (19, 46), (15, 40),
              (14, 34), (14, 17)]
    draw.polygon([((x - ORIGIN) * SCALE, (y - ORIGIN) * SCALE)
                  for x, y in shield], fill=teal)
    draw.rounded_rectangle(box((23, 19, 41, 45)), radius=3 * SCALE, fill=white)
    for end, y in [(37, 25), (33, 29)]:
        draw.rounded_rectangle(box((25.75, y - 1.25, end + 1.25, y + 1.25)),
                               radius=1.25 * SCALE, fill=teal)
    draw.ellipse(box((29, 32, 35, 38)), fill=teal)
    draw.rounded_rectangle(box((30.75, 36, 33.25, 42.25)), radius=SCALE, fill=teal)
    return image.resize((size, size), Image.Resampling.LANCZOS)


if __name__ == "__main__":
    output = ROOT / "src/pipeline/L2-Common/assets/CredLedger.ico"
    render(256).save(output, bitmap_format="bmp",
                     sizes=[(n, n) for n in (16, 20, 24, 32, 40, 48, 64, 128, 256)])
    print(output)
