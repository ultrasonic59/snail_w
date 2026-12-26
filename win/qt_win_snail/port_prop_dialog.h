#ifndef PORT_PROP_DIALOG_H
#define PORT_PROP_DIALOG_H

#include <QDialog>
#include <QStringList>
#include "ui_port_prop_dialog.h"
#include <QtSerialPort/QSerialPort>


class PortPropDialog : public QDialog
{
protected:
	Ui::Port_Prop_Dialog ui;

public:
	PortPropDialog(QWidget *parent = 0);
	~PortPropDialog();
	QString LastPortName;

	void GetProperties(QString &PortName);
	void SetProperties(QString PortName);
	void SetCandleMode(bool on);
	void SetCandleLists(const QStringList &protocols, const QStringList &interfaces, const QStringList &bauds);
	void SetCandleValues(const QString &protocol, const QString &interfaceName, const QString &baud);
	void GetCandleValues(QString &protocol, QString &interfaceName, QString &baud);

private:
	void ReloadCandlePorts();
	void UpdateCandleBaudState();
};

#endif // PORT_PROP_DIALOG_H
