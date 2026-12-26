#include <QThread>
#include <QDebug>
#include <QMetaObject>
#include <cstring>
#include "cmd_sender.h"

////extern void addfcs16( unsigned char *cp, int len );
/////extern int checkfcs16(unsigned char *cp, const int len );
extern QElapsedTimer el_timer;
extern int	el_time;

CcmdSender::CcmdSender(bool* data_ready, can_message_t* rsv_msg, dev_state_t* dev_state, bool* use_grbl) :
           QObject(0),
	       p_data_ready(data_ready),
	      p_use_grbl(use_grbl),
	       p_rsv_msg(rsv_msg),
	       p_dev_state(dev_state),
		   m_isConnected(false),
		   m_rawMode(false),
	       wait_ans(false),
		   COM_port_name("COM16")
{
m_pSerialPort = new QSerialPort(this);
out_buffer=new char[MAX_BUFF_SIZE];
connect(m_pSerialPort, SIGNAL(readyRead()), this, SLOT(handleRead()));
connect(m_pSerialPort, SIGNAL(errorOccurred(QSerialPort::SerialPortError)), this, SLOT(handleError(QSerialPort::SerialPortError)));

}
///========================================= 
bool parse_str(QString istr, can_message_t& can_message)
{
	bool rez = true;
	if (istr.mid(0, 1) != 't')
		return false;
	istr.remove('t');
	can_message.id= istr.mid(0, 3).toShort(0, 16);
	can_message.dlc= istr.mid(3, 1).toShort(0, 16);
	for (int ii = 0; ii < can_message.dlc; ii++)
	{
		can_message.data[ii]= istr.mid(ii*2+4,2).toShort(0, 16);
    }
return rez;
}

qint32 tst_coord = 0;
void CcmdSender::handleRead()
{
	if (m_rawMode) {
		pullRaw();
		return;
	}
	can_message_t t_can_message;
	if (!wait_ans)
///	if (1)
		{
		QByteArray d = m_pSerialPort->readAll();
		QString ds = d;
		parse_str(ds, t_can_message);
		quint8 t_axis = 0;
		switch (t_can_message.data[1])   ///axis
		{
		case AXIS_X:
			t_axis = XX;
			break;
		case AXIS_Y:
			t_axis = YY;
			break;
		case AXIS_Z:
			t_axis = ZZ;
			break;
		case DOZA_ID:
			t_axis = DZ;
			break;
		default:
			t_axis = NOT_AXIS;
			break;
		}

		switch (t_can_message.data[0])   ///cmd
		    {
		    case PUT_STAT_CMD:
				if (t_axis < NUM_AXIS)
				   {
					p_dev_state->coord[t_axis] = t_can_message.data[4]
						| (t_can_message.data[5] << 8)
						| (t_can_message.data[6] << 16)
						| (t_can_message.data[7] << 24);
					p_dev_state->states[t_axis] = t_can_message.data[2];
					emit s_state_changed(t_axis);
				   }
				break;
			case PUT_ENCODER_CMD:
				if (t_axis < NUM_AXIS)
				{
					p_dev_state->Coord_enc[t_axis] = t_can_message.data[2]
						| (t_can_message.data[3] << 8)
						| (t_can_message.data[4] << 16)
						| (t_can_message.data[5] << 24);
					p_dev_state->temper[t_axis] = t_can_message.data[6]
						| (t_can_message.data[7] << 8);
					emit s_state_changed(t_axis);
				}

				break;
			case PUT_ENC_COORD_CMD:
				if (t_axis < NUM_AXIS)
				{
					p_dev_state->Coord_enc[t_axis] = t_can_message.data[2]
						| (t_can_message.data[3] << 8)
						| (t_can_message.data[4] << 16)
						| (t_can_message.data[5] << 24);

					p_dev_state->obor_enc[t_axis] = t_can_message.data[6]
						| (t_can_message.data[7] << 8);
					emit s_state_changed(t_axis);
				}

				break;

			default:

				break;
		    }

///		emit s_state_changed();
	    }
///	else
///	{

///	}
}
void CcmdSender::handleError(QSerialPort::SerialPortError serialPortError)
{
if (serialPortError == QSerialPort::ReadError) {
	qDebug() << "I/O error on port" << m_pSerialPort->portName() << m_pSerialPort->errorString();
   }
}
///=====================================
bool CcmdSender::isConnected() const
{
    return m_isConnected;
}
bool CcmdSender::isRawOpen() const
{
	if (thread() != QThread::currentThread()) {
		bool ok = false;
		QMetaObject::invokeMethod(const_cast<CcmdSender*>(this), "sl_rawOpen", Qt::BlockingQueuedConnection, Q_RETURN_ARG(bool, ok));
		return ok;
	}
	return m_rawMode && m_pSerialPort && m_pSerialPort->isOpen();
}
void CcmdSender::pullRaw()
{
	if (!m_pSerialPort || !m_pSerialPort->isOpen())
		return;
	if (m_pSerialPort->bytesAvailable() > 0)
		m_rawBuffer.append(m_pSerialPort->readAll());
}
bool CcmdSender::openRaw(const QString& port, int baud)
{
	if (thread() != QThread::currentThread()) {
		bool ok = false;
		QMetaObject::invokeMethod(const_cast<CcmdSender*>(this), "sl_openRaw", Qt::BlockingQueuedConnection,
			Q_RETURN_ARG(bool, ok), Q_ARG(QString, port), Q_ARG(int, baud));
		return ok;
	}
	m_rawMode = false;
	m_rawBuffer.clear();
	if (m_pSerialPort->isOpen())
		m_pSerialPort->close();
	m_isConnected = false;
	COM_port_name = port;
	m_pSerialPort->setPortName(port);
	m_pSerialPort->setBaudRate(baud);
	m_pSerialPort->setDataBits(QSerialPort::Data8);
	m_pSerialPort->setParity(QSerialPort::NoParity);
	m_pSerialPort->setStopBits(QSerialPort::OneStop);
	m_pSerialPort->setFlowControl(QSerialPort::NoFlowControl);
	if (!m_pSerialPort->open(QSerialPort::ReadWrite))
		return false;
	m_rawMode = true;
	return true;
}
void CcmdSender::closeRaw()
{
	if (thread() != QThread::currentThread()) {
		QMetaObject::invokeMethod(this, "sl_closeRaw", Qt::BlockingQueuedConnection);
		return;
	}
	m_rawMode = false;
	m_rawBuffer.clear();
	if (m_pSerialPort->isOpen())
		m_pSerialPort->close();
	m_isConnected = false;
}
void CcmdSender::clearRaw()
{
	if (thread() != QThread::currentThread()) {
		QMetaObject::invokeMethod(this, "sl_clearRaw", Qt::BlockingQueuedConnection);
		return;
	}
	m_rawBuffer.clear();
	if (m_pSerialPort->isOpen())
		m_pSerialPort->clear();
}
QString CcmdSender::portError() const
{
	if (thread() != QThread::currentThread()) {
		QString err;
		QMetaObject::invokeMethod(const_cast<CcmdSender*>(this), "sl_portError", Qt::BlockingQueuedConnection, Q_RETURN_ARG(QString, err));
		return err;
	}
	return m_pSerialPort ? m_pSerialPort->errorString() : QString();
}
qint64 CcmdSender::writeRaw(const QByteArray& data)
{
	if (thread() != QThread::currentThread()) {
		qint64 written = -1;
		QMetaObject::invokeMethod(const_cast<CcmdSender*>(this), "sl_writeRaw", Qt::BlockingQueuedConnection,
			Q_RETURN_ARG(qint64, written), Q_ARG(QByteArray, data));
		return written;
	}
	if (!isRawOpen())
		return -1;
	qint64 written = m_pSerialPort->write(data);
	m_pSerialPort->waitForBytesWritten(WRITE_WAIT_DELAY);
	return written;
}
qint64 CcmdSender::writeRaw(const char* data, qint64 len)
{
	return writeRaw(QByteArray(data, (int)len));
}
bool CcmdSender::canReadLineRaw()
{
	if (thread() != QThread::currentThread()) {
		bool ok = false;
		QMetaObject::invokeMethod(const_cast<CcmdSender*>(this), "sl_canReadLine", Qt::BlockingQueuedConnection, Q_RETURN_ARG(bool, ok));
		return ok;
	}
	pullRaw();
	return m_rawBuffer.contains('\n');
}
qint64 CcmdSender::bytesAvailableRaw()
{
	if (thread() != QThread::currentThread()) {
		qint64 n = 0;
		QMetaObject::invokeMethod(const_cast<CcmdSender*>(this), "sl_bytesAvailable", Qt::BlockingQueuedConnection, Q_RETURN_ARG(qint64, n));
		return n;
	}
	pullRaw();
	return m_rawBuffer.size();
}
QByteArray CcmdSender::readLineRaw()
{
	if (thread() != QThread::currentThread()) {
		QByteArray line;
		QMetaObject::invokeMethod(const_cast<CcmdSender*>(this), "sl_readLineRaw", Qt::BlockingQueuedConnection, Q_RETURN_ARG(QByteArray, line));
		return line;
	}
	pullRaw();
	int idx = m_rawBuffer.indexOf('\n');
	if (idx < 0)
		return QByteArray();
	QByteArray line = m_rawBuffer.left(idx + 1);
	m_rawBuffer.remove(0, idx + 1);
	return line;
}
QByteArray CcmdSender::readRaw(int max)
{
	if (thread() != QThread::currentThread()) {
		QByteArray chunk;
		QMetaObject::invokeMethod(const_cast<CcmdSender*>(this), "sl_readRaw", Qt::BlockingQueuedConnection,
			Q_RETURN_ARG(QByteArray, chunk), Q_ARG(int, max));
		return chunk;
	}
	pullRaw();
	if (max <= 0 || m_rawBuffer.isEmpty())
		return QByteArray();
	if (max > m_rawBuffer.size())
		max = m_rawBuffer.size();
	QByteArray data = m_rawBuffer.left(max);
	m_rawBuffer.remove(0, max);
	return data;
}
bool CcmdSender::sl_openRaw(QString port, int baud)
{
	return openRaw(port, baud);
}
void CcmdSender::sl_closeRaw()
{
	closeRaw();
}
bool CcmdSender::sl_rawOpen()
{
	return isRawOpen();
}
void CcmdSender::sl_clearRaw()
{
	clearRaw();
}
QString CcmdSender::sl_portError()
{
	return portError();
}
qint64 CcmdSender::sl_writeRaw(QByteArray data)
{
	return writeRaw(data);
}
bool CcmdSender::sl_canReadLine()
{
	return canReadLineRaw();
}
qint64 CcmdSender::sl_bytesAvailable()
{
	return bytesAvailableRaw();
}
QByteArray CcmdSender::sl_readLineRaw()
{
	return readLineRaw();
}
QByteArray CcmdSender::sl_readRaw(int max)
{
	return readRaw(max);
}
bool CcmdSender::Res(char *res_data)
{
if ( (res_data == 0))
	return false;
	el_time = el_timer.elapsed();
	qDebug() << "Res:" << el_time;
wait_ans = true;
el_time = el_timer.elapsed();
qDebug() << "Res1:" << el_time;

if (!m_pSerialPort->waitForReadyRead(READ_WAIT_DELAY))
    {
	wait_ans = false;
	return false;
   }
quint64 len = m_pSerialPort->read(res_data, MAX_BUFF_SIZE);
wait_ans = false;
if (len == 0)
	return false;
el_time = el_timer.elapsed();
qDebug() << "Res2:" << el_time;
return true;
}
bool CcmdSender::send(char* sent_data)
{
	if (m_pSerialPort->isOpen() == false)
		return false;
	if ((sent_data == 0) )
		return false;
///	el_time = el_timer.elapsed();
///	qDebug() << "Send:" << el_time;

	m_pSerialPort->write(sent_data);
	if (!m_pSerialPort->waitForBytesWritten(WRITE_WAIT_DELAY))
		return false;
///	el_time = el_timer.elapsed();
////	qDebug() << "end_Send:" << el_time;
	return true;
}

void CcmdSender::config_port()
{
m_pSerialPort->setPortName(COM_port_name);
m_pSerialPort->setBaudRate(DEFAULT_BAUD_RATE);
m_pSerialPort->setDataBits(QSerialPort::Data8);
m_pSerialPort->setParity(QSerialPort::NoParity);
m_pSerialPort->setStopBits(QSerialPort::OneStop);
m_pSerialPort->setFlowControl(QSerialPort::NoFlowControl);
}
void CcmdSender::disconnectToDev()
{
m_rawMode = false;
m_rawBuffer.clear();
m_pSerialPort->close();
m_isConnected=false;
}

void CcmdSender::connectToDev()
{
config_port();
m_rawMode = false;
m_rawBuffer.clear();
m_isConnected = false;
if (m_pSerialPort->isOpen())
	m_pSerialPort->close();
bool tmp_rez = false;
if (!m_pSerialPort->open(QSerialPort::ReadWrite))
     return;

	tmp_rez = getVers(vers);
	if (!tmp_rez) {
		m_pSerialPort->close();
		return;
	}
	tmp_rez = setCanBaudRate(DEFAULT_CAN_BR);
	if (!tmp_rez) {
		m_pSerialPort->close();
		return;
	}
	tmp_rez = canOpen();
	if (!tmp_rez) {
		m_pSerialPort->close();
		return;
	}
m_isConnected = true;
 }
bool CcmdSender::getVers(char *vers) 
{
	char snd_dat[16];
	char rsv_dat[MAX_BUFF_SIZE] = { 0 };
	snd_dat[0] = CMD_VERS;
	snd_dat[1] = '\r';
	snd_dat[2] = 0;
	if(send(snd_dat))
	{
		if (Res(rsv_dat)) {
			if (vers)
				strcpy(vers, rsv_dat);
			return true;  ///
		}
	}
return false;  ///
}
bool CcmdSender::canOpen(void)
{
	char snd_dat[6];
	char rsv_dat[MAX_BUFF_SIZE] = { 0 };
	snd_dat[0] = CMD_OPEN;
	snd_dat[1] = '\r';
	snd_dat[2] = 0;
	if (send(snd_dat))
	{
		if (Res(rsv_dat))
			return true;  ///
	}
return false;  ///
}
bool CcmdSender::canClose(void)
{
	char snd_dat[6];
	char rsv_dat[MAX_BUFF_SIZE] = { 0 };
	snd_dat[0] = CMD_CLOSE;
	snd_dat[1] = '\r';
	snd_dat[2] = 0;
	if (send(snd_dat))
	{
		if (Res(rsv_dat))
			return true;  ///
	}
return false;  ///
}
///=================================================

static char* put_hex_digit(char* str, quint8 val) {
	char c;
	val &= 0x0f;
	if (val < 10) {
		c = val + '0';
	}
	else {
		c = val + 'A' - 10;
	}
*str++ = c;
return str;
}
static char* put_hex_byte(char* str, quint8 val) {
	str = put_hex_digit(str, val >> 4);
	str = put_hex_digit(str, val);
	return str;
}
///==================================================
bool CcmdSender::canSendResMsg(can_message_t msg) {
	bool rez;
	char rsv_dat[MAX_BUFF_SIZE] = { 0 };

el_time = el_timer.elapsed();
qDebug() << "canSendResMsg[send]:" << el_time;
rez = sl_can_send_msg1(&msg);
if (!rez)
   return rez;
for (int ii = 0; ii < 5; ii++) {
	if (Res(rsv_dat)) {
		///	*p_data_ready = true;
		can_message_t t_rsv_msg;
		parse_str(rsv_dat, t_rsv_msg);
		if (t_rsv_msg.data[0] == PUT_ACK) {
			emit s_rsv_can_dat(t_rsv_msg);
			el_time = el_timer.elapsed();
			qDebug() << "canSendResMsg1[rsv]:" << el_time;
			return true;  ///
		}
	}
}
el_time = el_timer.elapsed();
qDebug() << "canSendResMsg2:" << el_time;
qDebug() << "canSendResMsg_error" ;

	return false;  ///
}
bool CcmdSender::sl_can_send_msg1(can_message_t* msg) {
	char snd_dat[64];
	char* t_str = snd_dat;
	*t_str++ = CMD_SEND;
	t_str = put_hex_digit(t_str, msg->id >> 8);
	t_str = put_hex_byte(t_str, msg->id & 0xff);
	t_str = put_hex_digit(t_str, msg->dlc);
	for (quint8 ii = 0; ii < msg->dlc; ii++) {
		t_str = put_hex_byte(t_str, msg->data[ii]);
	}
	if ((msg->dlc > 8) || (msg->dlc == 0)) {
		qDebug() << "sl_can_send_msg1 dlc:" << msg->dlc << "data[0]=" << QString::number(msg->data[0], 16);
		return false;
	}
	if (msg->data[0] != GET_STAT_CMD) {
		qDebug() << "sl_can_send_msg1 data[0]=" << QString::number(msg->data[0], 16) << "dlc=" << msg->dlc;
		///	qDebug() << "snd_dat[3]" << QString::number(snd_dat[3], 16) << "snd_dat[4]" << QString::number(snd_dat[4], 16) << "snd_dat[5]" << QString::number(snd_dat[5], 16);

		///	qDebug() << "snd_dat[6]" << QString::number(snd_dat[6], 16) << "snd_dat[7]" << QString::number(snd_dat[7], 16) << "snd_dat[8]" << QString::number(snd_dat[8], 16);
		///	qDebug() << "snd_dat[9]" << QString::number(snd_dat[9], 16) << "snd_dat[10]" << QString::number(snd_dat[10], 16) << "snd_dat[11]" << QString::number(snd_dat[11], 16);

	}
	*t_str++ = '\r';
	*t_str++ = 0;
	///	el_time = el_timer.elapsed();
	///	qDebug() << "canSendResMsg[send]:" << el_time;
	if (send(snd_dat))
	{
		///		*p_data_ready = true;
		return true;  ///
	}
	return false;  ///
}

bool CcmdSender::sl_can_send_msg(can_message_t& msg) {
	char snd_dat[64];
	char* t_str = snd_dat;
	*t_str++ = CMD_SEND;
	t_str = put_hex_digit(t_str, msg.id >> 8);
	t_str = put_hex_byte(t_str, msg.id & 0xff);
	t_str = put_hex_digit(t_str, msg.dlc);
	for (quint8 ii = 0; ii < msg.dlc; ii++) {
		t_str = put_hex_byte(t_str, msg.data[ii]);
	}
	if ((msg.dlc > 8) || (msg.dlc == 0)) {
		qDebug() << "sl_can_send_msg dlc:" << msg.dlc << "data[0]=" << QString::number(msg.data[0], 16);
		return false;
	}
	if (msg.data[0] != GET_STAT_CMD) {
		qDebug() << "data[0]=" << QString::number(msg.data[0], 16)<<"dlc="<< msg.dlc;
	///	qDebug() << "snd_dat[3]" << QString::number(snd_dat[3], 16) << "snd_dat[4]" << QString::number(snd_dat[4], 16) << "snd_dat[5]" << QString::number(snd_dat[5], 16);

	///	qDebug() << "snd_dat[6]" << QString::number(snd_dat[6], 16) << "snd_dat[7]" << QString::number(snd_dat[7], 16) << "snd_dat[8]" << QString::number(snd_dat[8], 16);
	///	qDebug() << "snd_dat[9]" << QString::number(snd_dat[9], 16) << "snd_dat[10]" << QString::number(snd_dat[10], 16) << "snd_dat[11]" << QString::number(snd_dat[11], 16);

	}
	*t_str++ = '\r';
	*t_str++ = 0;
///	el_time = el_timer.elapsed();
///	qDebug() << "canSendResMsg[send]:" << el_time;
	if (send(snd_dat))
	{
///		*p_data_ready = true;
		return true;  ///
	}
return false;  ///
}
void CcmdSender::sl_req_status_axis(void)
{
	can_message_t t_can_message;
	t_can_message.id = X_AXIS_CAN_ID | Y_AXIS_CAN_ID | Z_AXIS_CAN_ID | DOZA_CAN_ID;
	t_can_message.dlc = 1;
	t_can_message.IDE = 0;
	t_can_message.RTR = 0;
	t_can_message.data[0] = GET_STAT_CMD;
	sl_can_send_msg(t_can_message);
///	emit s_send_msg(&t_can_message);
}

const char* slcan_get_baud_string(quint32 bps) {
	switch (bps) {
	case   10000: return "S0\r";
	case   20000: return "S1\r";
	case   50000: return "S2\r";
	case  100000: return "S3\r";
	case  125000: return "S4\r";
	case  250000: return "S5\r";
	case  500000: return "S6\r";
	case  800000: return "S7\r";
	case 1000000: return "S8\r";
	}
	return 0;
}

bool CcmdSender::setCanBaudRate(quint32 bps)
{
	char snd_dat[16];
	char rsv_dat[MAX_BUFF_SIZE] = { 0 };
	strcpy(snd_dat, slcan_get_baud_string(bps));
	
	if (send(snd_dat))
		if (Res(rsv_dat))
		{
		return true;  ///
	}
return false;  ///
}
bool CcmdSender::canSendCmdGo(quint32 id, go_cmd_t cmd)
{
can_message_t t_can_message;
t_can_message.id = id;
t_can_message.dlc = 8;
t_can_message.IDE = 0;
t_can_message.RTR = 0;
memcpy(t_can_message.data, (quint8*)&cmd, 8);
return canSendResMsg(t_can_message);
}

///====================================================
void CcmdSender::sl_connect(bool on_off)
{
	if (on_off)
		connectToDev();
	else
		disconnectToDev();
	emit s_connected(m_isConnected);

}
void CcmdSender::sl_set_com_name(QString name)
{
	COM_port_name = name;
}

/*
void CcmdSender::SlSendCmd(can_message_t* msg)
{
canSendResMsg(msg);
}
*/