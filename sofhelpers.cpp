#include "sofhelpers.h"
#include <queue>
#include <utility>

SofHelpers::SofHelpers() {}

void SofHelpers::floodFill(QPixmap& pm, int x, int y, const QColor& replacement)
{
    if (pm.isNull()) return;
    QImage im = pm.toImage();
    int w = im.width();
    int h = im.height();
    std::queue<std::pair<int, int>> q;
    std::vector<uint8_t> visited(static_cast<size_t>(w) * h, 0);
    auto idx = [w](int x, int y) { return static_cast<size_t>(y) * w + x; };
    q.push({x, y});
    QColor target = im.pixelColor(x, y);
    if (target == replacement) return;
    while (!q.empty())
    {
        std::pair<int, int> node = q.front();
        q.pop();
        int x = node.first, y = node.second;
        im.setPixelColor(x, y, replacement);
        for (int k = 0; k < 8; ++k) {
            const int nx = x + row[k];
            const int ny = y + col[k];
            if (nx < 0 || nx >= w || ny < 0 || ny >= h) continue;

            const size_t nIdx = idx(nx, ny);
            if (!visited[nIdx] && im.pixelColor(nx, ny) == target) {
                visited[nIdx] = 1;
                q.push({nx, ny});
            }
        }
    }
    pm = QPixmap::fromImage(im);
}