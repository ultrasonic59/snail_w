#include "port_prop_dialog.h"
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>

PortPropDialog::PortPropDialog(QWidget *parent) : 
	QDialog(parent, Qt::Window),
	ui()
{
ui.setupUi(this);
ui.comboBox_p->clear();
SetCandleMode(false);
connect(ui.comboBox_interface, &QComboBox::currentTextChanged, this, [this](const QString &) {
	UpdateCandleBaudState();
});
connect(ui.pushButton_reload, &QPushButton::clicked, this, [this]() {
	ReloadCandlePorts();
});
}

PortPropDialog::~PortPropDialog()
{

}



void PortPropDialog::GetProperties(QString &PortName)
{
PortName=ui.comboBox_p->currentText();
}

void PortPropDialog::SetProperties(QString PortName)
{
LastPortName = PortName;
////ui.comboBox_p->clear();
 foreach(const QSerialPortInfo &info, QSerialPortInfo::availablePorts())
	{
	if(info.description() != "")
		{
		ui.comboBox_p->addItem(info.portName());
		if(LastPortName == info.portName())
			ui.comboBox_p->setCurrentIndex( ui.comboBox_p->count() - 1 );		// переключаем на выбранный порт ?
		}
	}


}

void PortPropDialog::SetCandleMode(bool on)
{
ui.label_port->setVisible(!on);
ui.comboBox_p->setVisible(!on);
ui.label_protocol->setVisible(on);
ui.comboBox_protocol->setVisible(on);
ui.label_interface->setVisible(on);
ui.comboBox_interface->setVisible(on);
ui.pushButton_reload->setVisible(on);
ui.label_baud->setVisible(on);
ui.comboBox_baud->setVisible(on);
if (on) {
	setWindowTitle(QStringLiteral("Connect"));
	ui.pushButton_apply->setGeometry(220, 122, 93, 31);
	resize(330, 164);
} else {
	setWindowTitle(QStringLiteral("Set Com Port"));
	ui.pushButton_apply->setGeometry(180, 10, 93, 31);
	resize(319, 56);
}
}

void PortPropDialog::SetCandleLists(const QStringList &protocols, const QStringList &interfaces, const QStringList &bauds)
{
ui.comboBox_protocol->clear();
ui.comboBox_protocol->addItems(protocols);
ui.comboBox_interface->clear();
ui.comboBox_interface->addItems(interfaces);
ui.comboBox_baud->clear();
ui.comboBox_baud->addItems(bauds);
UpdateCandleBaudState();
}

void PortPropDialog::SetCandleValues(const QString &protocol, const QString &interfaceName, const QString &baud)
{
int protocolIndex = ui.comboBox_protocol->findText(protocol);
if (protocolIndex >= 0)
	ui.comboBox_protocol->setCurrentIndex(protocolIndex);
int interfaceIndex = ui.comboBox_interface->findText(interfaceName);
if (interfaceIndex >= 0)
	ui.comboBox_interface->setCurrentIndex(interfaceIndex);
int baudIndex = ui.comboBox_baud->findText(baud);
if (baudIndex >= 0)
	ui.comboBox_baud->setCurrentIndex(baudIndex);
UpdateCandleBaudState();
}

void PortPropDialog::GetCandleValues(QString &protocol, QString &interfaceName, QString &baud)
{
protocol = ui.comboBox_protocol->currentText();
interfaceName = ui.comboBox_interface->currentText();
baud = ui.comboBox_baud->currentText();
}

void PortPropDialog::ReloadCandlePorts()
{
const QString current = ui.comboBox_interface->currentText();
ui.comboBox_interface->clear();
foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts())
	ui.comboBox_interface->insertItem(0, info.portName());
ui.comboBox_interface->addItem(QStringLiteral("ETHERNET"));
int index = ui.comboBox_interface->findText(current);
if (index >= 0)
	ui.comboBox_interface->setCurrentIndex(index);
UpdateCandleBaudState();
}

void PortPropDialog::UpdateCandleBaudState()
{
const bool ethernet = ui.comboBox_interface->currentText() == QLatin1String("ETHERNET");
ui.comboBox_baud->setEnabled(!ethernet);
ui.comboBox_protocol->setEnabled(!ethernet);
if (ethernet) {
	int grip = ui.comboBox_protocol->findText(QStringLiteral("GRBL over IP"));
	if (grip >= 0)
		ui.comboBox_protocol->setCurrentIndex(grip);
}
}
