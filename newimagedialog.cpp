#include "newimagedialog.h"
#include "ui_newimagedialog.h"
#include <QColorDialog>
#include "sofhelpers.h"
#include "mainwindow.h"

NewImageDialog::NewImageDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::NewImageDialog)
{
    // Initialize to white to match the UI default (No this isn't vibecoded)
    col = QColor(255, 255, 255, 255);
    ui->setupUi(this);
    setEnabled(true);
}

NewImageDialog::~NewImageDialog()
{
    delete ui;
}

void NewImageDialog::on_pushButton_clicked()
{
    col = QColorDialog::getColor(Qt::white, this, tr("Set the background color"), QColorDialog::ShowAlphaChannel);
    ui->pushButton->setText(QString::fromStdString("Select color (currently #"
                                                   + SofHelpers::toHexString(static_cast<uint8_t>(col.red()))
                                                   + SofHelpers::toHexString(static_cast<uint8_t>(col.green()))
                                                   + SofHelpers::toHexString(static_cast<uint8_t>(col.blue()))
                                                   + SofHelpers::toHexString(static_cast<uint8_t>(col.alpha()))
                                                   + ")"));
}

void NewImageDialog::closeEvent(QCloseEvent* evt)
{
    parentWidget()->setEnabled(true);
}

void NewImageDialog::on_radioButton_toggled(bool checked)
{
    if (checked)
    {
        col = QColor(0, 0, 0, 0);
        ui->pushButton->setText(QString::fromStdString("Select color (currently #"
                                                       + SofHelpers::toHexString(static_cast<uint8_t>(col.red()))
                                                       + SofHelpers::toHexString(static_cast<uint8_t>(col.green()))
                                                       + SofHelpers::toHexString(static_cast<uint8_t>(col.blue()))
                                                       + SofHelpers::toHexString(static_cast<uint8_t>(col.alpha()))
                                                       + ")"));
        ui->pushButton->setEnabled(false);
    }
}


void NewImageDialog::on_radioButton_2_toggled(bool checked)
{
    if (checked)
    {
        ui->pushButton->setEnabled(true);
    }
}


void NewImageDialog::on_buttonBox_accepted()
{
    parentWidget()->setEnabled(true);
    dynamic_cast<MainWindow*>(parentWidget())->makeNewImage(col, ui->spinBox->value(), ui->spinBox_2->value());
}


void NewImageDialog::on_buttonBox_rejected()
{
    parentWidget()->setEnabled(true);
}

