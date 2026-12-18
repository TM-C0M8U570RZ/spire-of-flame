#include "sofgraphicsscene.h"
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsPixmapItem>
#include <QPainter>
#include "sofhelpers.h"

SofGraphicsScene::SofGraphicsScene(QObject *parent, const QColor& col)
    : QGraphicsScene{parent}
{
    this->col = col;
    this->tool = BRUSH;
    this->brushSize = 1;
    drawing = false;
}

SofGraphicsScene::SofGraphicsScene(const QRectF& sceneRect, QObject* parent, const QColor& col) : QGraphicsScene{sceneRect, parent}
{
    this->col = col;
    this->tool = BRUSH;
    this->brushSize = 1;
    drawing = false;
}

SofGraphicsScene::SofGraphicsScene(qreal x, qreal y, qreal width, qreal height, QObject* parent, const QColor& col) : QGraphicsScene{x, y, width, height, parent}
{
    this->col = col;
    this->tool = BRUSH;
    this->brushSize = 1;
    drawing = false;
}

SofGraphicsScene::~SofGraphicsScene()
{

}

SofGraphicsScene::SofTool SofGraphicsScene::getTool() const
{
    return tool;
}

void SofGraphicsScene::setTool(SofTool tool)
{
    this->tool = tool;
}

QColor SofGraphicsScene::getColor() const
{
    return col;
}

void SofGraphicsScene::setColor(const QColor& col)
{
    this->col = col;
}

int SofGraphicsScene::getBrushSize() const
{
    return brushSize;
}

void SofGraphicsScene::setBrushSize(int brushSize)
{
    this->brushSize = brushSize;
}

void SofGraphicsScene::mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    QList<QGraphicsItem*> items = this->items();
    if (mouseEvent->button() == Qt::LeftButton && items.size() > 1 && dynamic_cast<QGraphicsPixmapItem*>(items[0]) != nullptr)
    {
        if (tool == BRUSH)
        {
            drawing = true;
            paintStroke(dynamic_cast<QGraphicsPixmapItem*>(items[0]), static_cast<int>(mouseEvent->scenePos().x()), static_cast<int>(mouseEvent->scenePos().y()));
            mouseEvent->accept();
        }
        else if (tool == BUCKET)
        {
            QPixmap pm = dynamic_cast<QGraphicsPixmapItem*>(items[0])->pixmap();
            SofHelpers::floodFill(pm, static_cast<int>(mouseEvent->scenePos().x()), static_cast<int>(mouseEvent->scenePos().y()), col);
            dynamic_cast<QGraphicsPixmapItem*>(items[0])->setPixmap(pm);
        }
    }
}

void SofGraphicsScene::paintStroke(QGraphicsPixmapItem* item, int mouseX, int mouseY)
{
    QPixmap pm = item->pixmap();
    QPainter paint(&pm);
    int x = ((mouseX - (brushSize / 2)) >= 0) ? mouseX - (brushSize / 2) : 0;
    int y = ((mouseY - (brushSize / 2)) >= 0) ? mouseY - (brushSize / 2) : 0;
    int width = ((mouseX + (brushSize / 2)) < pm.width()) ? brushSize : (pm.width() - mouseX);
    int height = ((mouseY + (brushSize / 2)) < pm.height()) ? brushSize : (pm.height() - mouseY);
    paint.fillRect(x, y, width, height, col);
    paint.end();
    item->setPixmap(pm);
}

void SofGraphicsScene::mouseMoveEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    if (drawing && tool == BRUSH && (mouseEvent->buttons() & Qt::LeftButton))
    {
        QList<QGraphicsItem*> items = this->items();
        paintStroke(dynamic_cast<QGraphicsPixmapItem*>(items[0]), static_cast<int>(mouseEvent->scenePos().x()), static_cast<int>(mouseEvent->scenePos().y()));
        mouseEvent->accept();
    }
}

void SofGraphicsScene::mouseReleaseEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    if (drawing && mouseEvent->button() == Qt::LeftButton)
    {
        drawing = false;
        mouseEvent->accept();
    }
}