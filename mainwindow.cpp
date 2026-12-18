#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <memory>
#include <QPainter>
#include "newimagedialog.h"
#include <QGraphicsPixmapItem>
#include <QDebug>
#include <QColorDialog>
#include "sofhelpers.h"
#include "sofgraphicsscene.h"
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    nid = nullptr;
    items = std::vector<QGraphicsItem*>(0);
    ui->graphicsView->setScene(new SofGraphicsScene(0, 0, 256, 256, ui->graphicsView));
    filepath = std::filesystem::path();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionSave_triggered()
{
    if (filepath.empty())
    {
        filepath = std::filesystem::path(QFileDialog::getSaveFileName(this, tr("Save image"), "", tr("Portable Network Graphics (*.png);;Joint Photographic Experts Group (*.jpg)")).toStdString());
    }
    if (!filepath.empty())
    {
        items[0]->setVisible(false);
        QPixmap pm(static_cast<int>(ui->graphicsView->sceneRect().width()), static_cast<int>(ui->graphicsView->sceneRect().height()));
        pm.fill(Qt::transparent);
        QPainter paint(&pm);
        ui->graphicsView->scene()->render(&paint);
        paint.end();
        pm.save(QString::fromStdString(filepath.string()));
        items[0]->setVisible(true);
    }
}

void MainWindow::makeNewImage(const QColor& bg, int width, int height)
{
    ui->graphicsView->scene()->clear();
    items.clear();
    QPixmap fakePngTile(":/romfs/fake.png");
    QPixmap fakePng(width, height);
    fakePng.fill(Qt::transparent);
    QPainter paint(&fakePng);
    paint.drawTiledPixmap(0, 0, width, height, fakePngTile);
    paint.end();
    ui->graphicsView->setSceneRect(0, 0, width, height);
    items.push_back(ui->graphicsView->scene()->addPixmap(fakePng));
    items.back()->setPos(0, 0);
    items.back()->setZValue(0);
    QPixmap canvas(width, height);
    canvas.fill(bg);
    items.push_back(ui->graphicsView->scene()->addPixmap(canvas));
    items.back()->setPos(0, 0);
    items.back()->setZValue(1);
    ui->graphicsView->setEnabled(true);
}

void MainWindow::on_actionNew_triggered()
{
    setEnabled(false);
    nid = std::make_shared<NewImageDialog>(this);
    nid->show();
}


void MainWindow::on_pushButton_clicked()
{

    QColor col = QColorDialog::getColor(Qt::white, this, tr("Set the background color"), QColorDialog::ShowAlphaChannel);
    ui->pushButton->setText(QString::fromStdString("Select color (currently #"
                                                   + SofHelpers::toHexString(static_cast<uint8_t>(col.red()))
                                                   + SofHelpers::toHexString(static_cast<uint8_t>(col.green()))
                                                   + SofHelpers::toHexString(static_cast<uint8_t>(col.blue()))
                                                   + SofHelpers::toHexString(static_cast<uint8_t>(col.alpha()))
                                                   + ")"));
    dynamic_cast<SofGraphicsScene*>(ui->graphicsView->scene())->setColor(col);
}


void MainWindow::on_spinBox_valueChanged(int arg1)
{
    dynamic_cast<SofGraphicsScene*>(ui->graphicsView->scene())->setBrushSize(arg1);
}


void MainWindow::on_radioButton_toggled(bool checked)
{
    if (checked)
    {
        dynamic_cast<SofGraphicsScene*>(ui->graphicsView->scene())->setTool(SofGraphicsScene::BRUSH);
    }
}


void MainWindow::on_radioButton_2_toggled(bool checked)
{
    if (checked)
    {
        dynamic_cast<SofGraphicsScene*>(ui->graphicsView->scene())->setTool(SofGraphicsScene::BUCKET);
    }
}


void MainWindow::on_actionSave_as_triggered()
{
    std::filesystem::path original = filepath;
    filepath = std::filesystem::path(QFileDialog::getSaveFileName(this, tr("Save image"), "", tr("Portable Network Graphics (*.png);;Joint Photographic Experts Group (*.jpg)")).toStdString());
    if (!filepath.empty())
    {
        items[0]->setVisible(false);
        QPixmap pm(static_cast<int>(ui->graphicsView->sceneRect().width()), static_cast<int>(ui->graphicsView->sceneRect().height()));
        pm.fill(Qt::transparent);
        QPainter paint(&pm);
        ui->graphicsView->scene()->render(&paint);
        paint.end();
        pm.save(QString::fromStdString(filepath.string()));
        items[0]->setVisible(true);
    }
    filepath = original;
}


void MainWindow::on_actionOpen_triggered()
{
    std::filesystem::path original = filepath;
    filepath = std::filesystem::path(QFileDialog::getOpenFileName(this, tr("Save image"), "", tr("Portable Network Graphics (*.png);;Joint Photographic Experts Group (*.jpg)")).toStdString());
    if (!filepath.empty())
    {
        ui->graphicsView->scene()->clear();
        items.clear();
        QPixmap canvas(QString::fromStdString(filepath.string()));
        int width = canvas.width();
        int height = canvas.height();
        QPixmap fakePngTile(":/romfs/fake.png");
        QPixmap fakePng(width, height);
        fakePng.fill(Qt::transparent);
        QPainter paint(&fakePng);
        paint.drawTiledPixmap(0, 0, width, height, fakePngTile);
        paint.end();
        ui->graphicsView->setSceneRect(0, 0, width, height);
        items.push_back(ui->graphicsView->scene()->addPixmap(fakePng));
        items.back()->setPos(0, 0);
        items.back()->setZValue(0);
        items.push_back(ui->graphicsView->scene()->addPixmap(canvas));
        items.back()->setPos(0, 0);
        items.back()->setZValue(1);
        ui->graphicsView->setEnabled(true);
    }
    else
    {
        filepath = original;
    }
}

