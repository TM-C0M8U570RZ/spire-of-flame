#ifndef SOFGRAPHICSSCENE_H
#define SOFGRAPHICSSCENE_H

#include <QGraphicsScene>
#include <QObject>
#include <QWidget>
#include <cstdint>
#include <QColor>

class SofGraphicsScene : public QGraphicsScene
{
    Q_OBJECT
public:
    enum SofTool : uint8_t {
        BRUSH = 0,
        BUCKET
    };
    explicit SofGraphicsScene(QObject *parent = nullptr, const QColor& col = QColor(0, 0, 0, 255));
    SofGraphicsScene(const QRectF& sceneRect, QObject* parent = nullptr, const QColor& col = QColor(0, 0, 0, 255));
    SofGraphicsScene(qreal x, qreal y, qreal width, qreal height, QObject* parent = nullptr, const QColor& col = QColor(0, 0, 0, 255));
    virtual ~SofGraphicsScene();
    SofTool getTool() const;
    void setTool(SofTool tool);
    QColor getColor() const;
    void setColor(const QColor& col);
    int getBrushSize() const;
    void setBrushSize(int brushSize);

protected:
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent) override;
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent *mouseEvent) override;
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent *mouseEvent) override;
    void paintStroke(QGraphicsPixmapItem* item, int mouseX, int mouseY);

private:
    SofTool tool;
    int brushSize;
    QColor col;
    bool drawing;
};

#endif // SOFGRAPHICSSCENE_H
