#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QColor>
#include <vector>
#include <QGraphicsItem>
#include <filesystem>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class NewImageDialog;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    void makeNewImage(const QColor& bg, int width, int height);

private slots:
    void on_actionSave_triggered();

    void on_actionNew_triggered();

    void on_pushButton_clicked();

    void on_spinBox_valueChanged(int arg1);

    void on_radioButton_toggled(bool checked);

    void on_radioButton_2_toggled(bool checked);

    void on_actionSave_as_triggered();

    void on_actionOpen_triggered();

private:
    Ui::MainWindow *ui;
    std::vector<QGraphicsItem*> items;
    std::shared_ptr<NewImageDialog> nid;
    std::filesystem::path filepath;
};
#endif // MAINWINDOW_H
