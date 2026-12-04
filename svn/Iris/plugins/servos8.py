# -*- coding: utf-8 -*-

# Form implementation generated from reading ui file 'servos8.ui'
#
# Created: Sat Aug  4 20:25:41 2007
#      by: PyQt4 UI code generator 4.1
#
# WARNING! All changes made in this file will be lost!

import sys, libStargate # ***
from PyQt4 import QtCore, QtGui

class Ui_Form(object):
# ***
    def __init__ (self, info, progressBar, boxes):
        self.__server = None
        self.__serverPort = None
        self.info = info
        self.progressBar = progressBar
        self.portEdit, self.serverEdit, self.stateLabel = boxes
# ***

    def setupUi(self, Form):
        Form.setObjectName("Form")
        Form.resize(QtCore.QSize(QtCore.QRect(0,0,343,596).size()).expandedTo(Form.minimumSizeHint()))

        self.vboxlayout = QtGui.QVBoxLayout(Form)
        self.vboxlayout.setMargin(9)
        self.vboxlayout.setSpacing(6)
        self.vboxlayout.setObjectName("vboxlayout")

        self.groupBox = QtGui.QGroupBox(Form)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(7),QtGui.QSizePolicy.Policy(7))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.groupBox.sizePolicy().hasHeightForWidth())
        self.groupBox.setSizePolicy(sizePolicy)
        self.groupBox.setObjectName("groupBox")

        self.vboxlayout1 = QtGui.QVBoxLayout(self.groupBox)
        self.vboxlayout1.setMargin(9)
        self.vboxlayout1.setSpacing(6)
        self.vboxlayout1.setObjectName("vboxlayout1")

        self.hboxlayout = QtGui.QHBoxLayout()
        self.hboxlayout.setMargin(0)
        self.hboxlayout.setSpacing(6)
        self.hboxlayout.setObjectName("hboxlayout")

        self.label = QtGui.QLabel(self.groupBox)
        self.label.setObjectName("label")
        self.hboxlayout.addWidget(self.label)

        self.horizontalSlider = QtGui.QSlider(self.groupBox)
        self.horizontalSlider.setMinimumSize(QtCore.QSize(100,0))
        self.horizontalSlider.setMinimum(-90)
        self.horizontalSlider.setMaximum(90)
        self.horizontalSlider.setOrientation(QtCore.Qt.Horizontal)
        self.horizontalSlider.setObjectName("horizontalSlider")
        self.hboxlayout.addWidget(self.horizontalSlider)

        self.checkBox = QtGui.QCheckBox(self.groupBox)
        self.checkBox.setChecked(True)
        self.checkBox.setObjectName("checkBox")
        self.hboxlayout.addWidget(self.checkBox)

        self.lcdNumber = QtGui.QLCDNumber(self.groupBox)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(1),QtGui.QSizePolicy.Policy(1))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lcdNumber.sizePolicy().hasHeightForWidth())
        self.lcdNumber.setSizePolicy(sizePolicy)
        self.lcdNumber.setFrameShape(QtGui.QFrame.Box)
        self.lcdNumber.setNumDigits(3)
        self.lcdNumber.setMode(QtGui.QLCDNumber.Dec)
        self.lcdNumber.setSegmentStyle(QtGui.QLCDNumber.Flat)
        self.lcdNumber.setObjectName("lcdNumber")
        self.hboxlayout.addWidget(self.lcdNumber)
        self.vboxlayout1.addLayout(self.hboxlayout)

        self.hboxlayout1 = QtGui.QHBoxLayout()
        self.hboxlayout1.setMargin(0)
        self.hboxlayout1.setSpacing(6)
        self.hboxlayout1.setObjectName("hboxlayout1")

        self.label_2 = QtGui.QLabel(self.groupBox)
        self.label_2.setObjectName("label_2")
        self.hboxlayout1.addWidget(self.label_2)

        self.horizontalSlider_2 = QtGui.QSlider(self.groupBox)
        self.horizontalSlider_2.setMinimumSize(QtCore.QSize(100,0))
        self.horizontalSlider_2.setMinimum(-90)
        self.horizontalSlider_2.setMaximum(90)
        self.horizontalSlider_2.setOrientation(QtCore.Qt.Horizontal)
        self.horizontalSlider_2.setObjectName("horizontalSlider_2")
        self.hboxlayout1.addWidget(self.horizontalSlider_2)

        self.checkBox_2 = QtGui.QCheckBox(self.groupBox)
        self.checkBox_2.setChecked(True)
        self.checkBox_2.setObjectName("checkBox_2")
        self.hboxlayout1.addWidget(self.checkBox_2)

        self.lcdNumber_2 = QtGui.QLCDNumber(self.groupBox)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(1),QtGui.QSizePolicy.Policy(1))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lcdNumber_2.sizePolicy().hasHeightForWidth())
        self.lcdNumber_2.setSizePolicy(sizePolicy)
        self.lcdNumber_2.setNumDigits(3)
        self.lcdNumber_2.setSegmentStyle(QtGui.QLCDNumber.Flat)
        self.lcdNumber_2.setObjectName("lcdNumber_2")
        self.hboxlayout1.addWidget(self.lcdNumber_2)
        self.vboxlayout1.addLayout(self.hboxlayout1)

        self.hboxlayout2 = QtGui.QHBoxLayout()
        self.hboxlayout2.setMargin(0)
        self.hboxlayout2.setSpacing(6)
        self.hboxlayout2.setObjectName("hboxlayout2")

        self.label_3 = QtGui.QLabel(self.groupBox)
        self.label_3.setObjectName("label_3")
        self.hboxlayout2.addWidget(self.label_3)

        self.horizontalSlider_3 = QtGui.QSlider(self.groupBox)
        self.horizontalSlider_3.setMinimumSize(QtCore.QSize(100,0))
        self.horizontalSlider_3.setMinimum(-90)
        self.horizontalSlider_3.setMaximum(90)
        self.horizontalSlider_3.setOrientation(QtCore.Qt.Horizontal)
        self.horizontalSlider_3.setObjectName("horizontalSlider_3")
        self.hboxlayout2.addWidget(self.horizontalSlider_3)

        self.checkBox_3 = QtGui.QCheckBox(self.groupBox)
        self.checkBox_3.setChecked(True)
        self.checkBox_3.setObjectName("checkBox_3")
        self.hboxlayout2.addWidget(self.checkBox_3)

        self.lcdNumber_3 = QtGui.QLCDNumber(self.groupBox)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(1),QtGui.QSizePolicy.Policy(1))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lcdNumber_3.sizePolicy().hasHeightForWidth())
        self.lcdNumber_3.setSizePolicy(sizePolicy)
        self.lcdNumber_3.setNumDigits(3)
        self.lcdNumber_3.setSegmentStyle(QtGui.QLCDNumber.Flat)
        self.lcdNumber_3.setObjectName("lcdNumber_3")
        self.hboxlayout2.addWidget(self.lcdNumber_3)
        self.vboxlayout1.addLayout(self.hboxlayout2)

        self.hboxlayout3 = QtGui.QHBoxLayout()
        self.hboxlayout3.setMargin(0)
        self.hboxlayout3.setSpacing(6)
        self.hboxlayout3.setObjectName("hboxlayout3")

        self.label_4 = QtGui.QLabel(self.groupBox)
        self.label_4.setObjectName("label_4")
        self.hboxlayout3.addWidget(self.label_4)

        self.horizontalSlider_4 = QtGui.QSlider(self.groupBox)
        self.horizontalSlider_4.setMinimumSize(QtCore.QSize(100,0))
        self.horizontalSlider_4.setMinimum(-90)
        self.horizontalSlider_4.setMaximum(90)
        self.horizontalSlider_4.setOrientation(QtCore.Qt.Horizontal)
        self.horizontalSlider_4.setObjectName("horizontalSlider_4")
        self.hboxlayout3.addWidget(self.horizontalSlider_4)

        self.checkBox_4 = QtGui.QCheckBox(self.groupBox)
        self.checkBox_4.setChecked(True)
        self.checkBox_4.setObjectName("checkBox_4")
        self.hboxlayout3.addWidget(self.checkBox_4)

        self.lcdNumber_4 = QtGui.QLCDNumber(self.groupBox)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(1),QtGui.QSizePolicy.Policy(1))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lcdNumber_4.sizePolicy().hasHeightForWidth())
        self.lcdNumber_4.setSizePolicy(sizePolicy)
        self.lcdNumber_4.setNumDigits(3)
        self.lcdNumber_4.setSegmentStyle(QtGui.QLCDNumber.Flat)
        self.lcdNumber_4.setObjectName("lcdNumber_4")
        self.hboxlayout3.addWidget(self.lcdNumber_4)
        self.vboxlayout1.addLayout(self.hboxlayout3)

        self.hboxlayout4 = QtGui.QHBoxLayout()
        self.hboxlayout4.setMargin(0)
        self.hboxlayout4.setSpacing(6)
        self.hboxlayout4.setObjectName("hboxlayout4")

        self.label_5 = QtGui.QLabel(self.groupBox)
        self.label_5.setObjectName("label_5")
        self.hboxlayout4.addWidget(self.label_5)

        self.horizontalSlider_5 = QtGui.QSlider(self.groupBox)
        self.horizontalSlider_5.setMinimumSize(QtCore.QSize(100,0))
        self.horizontalSlider_5.setMinimum(-90)
        self.horizontalSlider_5.setMaximum(90)
        self.horizontalSlider_5.setOrientation(QtCore.Qt.Horizontal)
        self.horizontalSlider_5.setObjectName("horizontalSlider_5")
        self.hboxlayout4.addWidget(self.horizontalSlider_5)

        self.checkBox_5 = QtGui.QCheckBox(self.groupBox)
        self.checkBox_5.setChecked(True)
        self.checkBox_5.setObjectName("checkBox_5")
        self.hboxlayout4.addWidget(self.checkBox_5)

        self.lcdNumber_5 = QtGui.QLCDNumber(self.groupBox)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(1),QtGui.QSizePolicy.Policy(1))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lcdNumber_5.sizePolicy().hasHeightForWidth())
        self.lcdNumber_5.setSizePolicy(sizePolicy)
        self.lcdNumber_5.setFrameShadow(QtGui.QFrame.Raised)
        self.lcdNumber_5.setNumDigits(3)
        self.lcdNumber_5.setSegmentStyle(QtGui.QLCDNumber.Flat)
        self.lcdNumber_5.setObjectName("lcdNumber_5")
        self.hboxlayout4.addWidget(self.lcdNumber_5)
        self.vboxlayout1.addLayout(self.hboxlayout4)

        self.hboxlayout5 = QtGui.QHBoxLayout()
        self.hboxlayout5.setMargin(0)
        self.hboxlayout5.setSpacing(6)
        self.hboxlayout5.setObjectName("hboxlayout5")

        self.label_6 = QtGui.QLabel(self.groupBox)
        self.label_6.setObjectName("label_6")
        self.hboxlayout5.addWidget(self.label_6)

        self.horizontalSlider_6 = QtGui.QSlider(self.groupBox)
        self.horizontalSlider_6.setMinimumSize(QtCore.QSize(100,0))
        self.horizontalSlider_6.setMinimum(-90)
        self.horizontalSlider_6.setMaximum(90)
        self.horizontalSlider_6.setOrientation(QtCore.Qt.Horizontal)
        self.horizontalSlider_6.setObjectName("horizontalSlider_6")
        self.hboxlayout5.addWidget(self.horizontalSlider_6)

        self.checkBox_6 = QtGui.QCheckBox(self.groupBox)
        self.checkBox_6.setChecked(True)
        self.checkBox_6.setObjectName("checkBox_6")
        self.hboxlayout5.addWidget(self.checkBox_6)

        self.lcdNumber_6 = QtGui.QLCDNumber(self.groupBox)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(1),QtGui.QSizePolicy.Policy(1))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lcdNumber_6.sizePolicy().hasHeightForWidth())
        self.lcdNumber_6.setSizePolicy(sizePolicy)
        self.lcdNumber_6.setNumDigits(3)
        self.lcdNumber_6.setSegmentStyle(QtGui.QLCDNumber.Flat)
        self.lcdNumber_6.setObjectName("lcdNumber_6")
        self.hboxlayout5.addWidget(self.lcdNumber_6)
        self.vboxlayout1.addLayout(self.hboxlayout5)

        self.hboxlayout6 = QtGui.QHBoxLayout()
        self.hboxlayout6.setMargin(0)
        self.hboxlayout6.setSpacing(6)
        self.hboxlayout6.setObjectName("hboxlayout6")

        self.label_7 = QtGui.QLabel(self.groupBox)
        self.label_7.setObjectName("label_7")
        self.hboxlayout6.addWidget(self.label_7)

        self.horizontalSlider_7 = QtGui.QSlider(self.groupBox)
        self.horizontalSlider_7.setMinimumSize(QtCore.QSize(100,0))
        self.horizontalSlider_7.setMinimum(-90)
        self.horizontalSlider_7.setMaximum(90)
        self.horizontalSlider_7.setOrientation(QtCore.Qt.Horizontal)
        self.horizontalSlider_7.setObjectName("horizontalSlider_7")
        self.hboxlayout6.addWidget(self.horizontalSlider_7)

        self.checkBox_7 = QtGui.QCheckBox(self.groupBox)
        self.checkBox_7.setChecked(True)
        self.checkBox_7.setObjectName("checkBox_7")
        self.hboxlayout6.addWidget(self.checkBox_7)

        self.lcdNumber_7 = QtGui.QLCDNumber(self.groupBox)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(1),QtGui.QSizePolicy.Policy(1))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lcdNumber_7.sizePolicy().hasHeightForWidth())
        self.lcdNumber_7.setSizePolicy(sizePolicy)
        self.lcdNumber_7.setNumDigits(3)
        self.lcdNumber_7.setSegmentStyle(QtGui.QLCDNumber.Flat)
        self.lcdNumber_7.setObjectName("lcdNumber_7")
        self.hboxlayout6.addWidget(self.lcdNumber_7)
        self.vboxlayout1.addLayout(self.hboxlayout6)

        self.hboxlayout7 = QtGui.QHBoxLayout()
        self.hboxlayout7.setMargin(0)
        self.hboxlayout7.setSpacing(6)
        self.hboxlayout7.setObjectName("hboxlayout7")

        self.label_8 = QtGui.QLabel(self.groupBox)
        self.label_8.setObjectName("label_8")
        self.hboxlayout7.addWidget(self.label_8)

        self.horizontalSlider_8 = QtGui.QSlider(self.groupBox)
        self.horizontalSlider_8.setMinimumSize(QtCore.QSize(100,0))
        self.horizontalSlider_8.setMinimum(-90)
        self.horizontalSlider_8.setMaximum(90)
        self.horizontalSlider_8.setOrientation(QtCore.Qt.Horizontal)
        self.horizontalSlider_8.setObjectName("horizontalSlider_8")
        self.hboxlayout7.addWidget(self.horizontalSlider_8)

        self.checkBox_8 = QtGui.QCheckBox(self.groupBox)
        self.checkBox_8.setChecked(True)
        self.checkBox_8.setObjectName("checkBox_8")
        self.hboxlayout7.addWidget(self.checkBox_8)

        self.lcdNumber_8 = QtGui.QLCDNumber(self.groupBox)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(1),QtGui.QSizePolicy.Policy(1))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lcdNumber_8.sizePolicy().hasHeightForWidth())
        self.lcdNumber_8.setSizePolicy(sizePolicy)
        self.lcdNumber_8.setNumDigits(3)
        self.lcdNumber_8.setSegmentStyle(QtGui.QLCDNumber.Flat)
        self.lcdNumber_8.setObjectName("lcdNumber_8")
        self.hboxlayout7.addWidget(self.lcdNumber_8)
        self.vboxlayout1.addLayout(self.hboxlayout7)
        self.vboxlayout.addWidget(self.groupBox)

        self.groupBox_2 = QtGui.QGroupBox(Form)
        self.groupBox_2.setObjectName("groupBox_2")

        self.vboxlayout2 = QtGui.QVBoxLayout(self.groupBox_2)
        self.vboxlayout2.setMargin(9)
        self.vboxlayout2.setSpacing(6)
        self.vboxlayout2.setObjectName("vboxlayout2")

        self.tableWidget = QtGui.QTableWidget(self.groupBox_2)
        self.tableWidget.setObjectName("tableWidget")
        self.vboxlayout2.addWidget(self.tableWidget)

        self.hboxlayout8 = QtGui.QHBoxLayout()
        self.hboxlayout8.setMargin(0)
        self.hboxlayout8.setSpacing(6)
        self.hboxlayout8.setObjectName("hboxlayout8")

        self.toolButton = QtGui.QToolButton(self.groupBox_2)
        self.toolButton.setIcon(QtGui.QIcon("../sig_icon.svg"))
        self.toolButton.setObjectName("toolButton")
        self.hboxlayout8.addWidget(self.toolButton)

        self.lineEdit = QtGui.QLineEdit(self.groupBox_2)
        self.lineEdit.setObjectName("lineEdit")
        self.hboxlayout8.addWidget(self.lineEdit)

        self.pushButton = QtGui.QPushButton(self.groupBox_2)
        self.pushButton.setObjectName("pushButton")
        self.hboxlayout8.addWidget(self.pushButton)

        self.pushButton_2 = QtGui.QPushButton(self.groupBox_2)
        self.pushButton_2.setObjectName("pushButton_2")
        self.hboxlayout8.addWidget(self.pushButton_2)
        self.vboxlayout2.addLayout(self.hboxlayout8)
        self.vboxlayout.addWidget(self.groupBox_2)

        self.retranslateUi(Form)
        QtCore.QObject.connect(self.horizontalSlider_8,QtCore.SIGNAL("valueChanged(int)"),self.lcdNumber_8.display)
        QtCore.QObject.connect(self.horizontalSlider_7,QtCore.SIGNAL("valueChanged(int)"),self.lcdNumber_7.display)
        QtCore.QObject.connect(self.horizontalSlider_6,QtCore.SIGNAL("valueChanged(int)"),self.lcdNumber_6.display)
        QtCore.QObject.connect(self.horizontalSlider_5,QtCore.SIGNAL("valueChanged(int)"),self.lcdNumber_5.display)
        QtCore.QObject.connect(self.horizontalSlider_4,QtCore.SIGNAL("valueChanged(int)"),self.lcdNumber_4.display)
        QtCore.QObject.connect(self.horizontalSlider_3,QtCore.SIGNAL("valueChanged(int)"),self.lcdNumber_3.display)
        QtCore.QObject.connect(self.horizontalSlider_2,QtCore.SIGNAL("valueChanged(int)"),self.lcdNumber_2.display)
        QtCore.QObject.connect(self.horizontalSlider,QtCore.SIGNAL("valueChanged(int)"),self.lcdNumber.display)
# ***
        QtCore.QObject.connect(self.horizontalSlider,QtCore.SIGNAL("valueChanged(int)"),self.__servo1)
        QtCore.QObject.connect(self.horizontalSlider_2,QtCore.SIGNAL("valueChanged(int)"),self.__servo2)
        QtCore.QObject.connect(self.horizontalSlider_3,QtCore.SIGNAL("valueChanged(int)"),self.__servo3)
        QtCore.QObject.connect(self.horizontalSlider_4,QtCore.SIGNAL("valueChanged(int)"),self.__servo4)
        QtCore.QObject.connect(self.horizontalSlider_5,QtCore.SIGNAL("valueChanged(int)"),self.__servo5)
        QtCore.QObject.connect(self.horizontalSlider_6,QtCore.SIGNAL("valueChanged(int)"),self.__servo6)
        QtCore.QObject.connect(self.horizontalSlider_7,QtCore.SIGNAL("valueChanged(int)"),self.__servo7)
        QtCore.QObject.connect(self.horizontalSlider_8,QtCore.SIGNAL("valueChanged(int)"),self.__servo8)
# ***
        # QtCore.QMetaObject.connectSlotsByName(Form) # ***

    def retranslateUi(self, Form):
        Form.setWindowTitle(QtGui.QApplication.translate("Form", "Form", None, QtGui.QApplication.UnicodeUTF8))
        self.groupBox.setTitle(QtGui.QApplication.translate("Form", "Servos 8", None, QtGui.QApplication.UnicodeUTF8))
        self.label.setText(QtGui.QApplication.translate("Form", "Servo 1", None, QtGui.QApplication.UnicodeUTF8))
        self.checkBox.setText(QtGui.QApplication.translate("Form", "Enabled", None, QtGui.QApplication.UnicodeUTF8))
        self.label_2.setText(QtGui.QApplication.translate("Form", "Servo 2", None, QtGui.QApplication.UnicodeUTF8))
        self.checkBox_2.setText(QtGui.QApplication.translate("Form", "Enabled", None, QtGui.QApplication.UnicodeUTF8))
        self.label_3.setText(QtGui.QApplication.translate("Form", "Servo 3", None, QtGui.QApplication.UnicodeUTF8))
        self.checkBox_3.setText(QtGui.QApplication.translate("Form", "Enabled", None, QtGui.QApplication.UnicodeUTF8))
        self.label_4.setText(QtGui.QApplication.translate("Form", "Servo 4", None, QtGui.QApplication.UnicodeUTF8))
        self.checkBox_4.setText(QtGui.QApplication.translate("Form", "Enabled", None, QtGui.QApplication.UnicodeUTF8))
        self.label_5.setText(QtGui.QApplication.translate("Form", "Servo 5", None, QtGui.QApplication.UnicodeUTF8))
        self.checkBox_5.setText(QtGui.QApplication.translate("Form", "Enabled", None, QtGui.QApplication.UnicodeUTF8))
        self.label_6.setText(QtGui.QApplication.translate("Form", "Servo 6", None, QtGui.QApplication.UnicodeUTF8))
        self.checkBox_6.setText(QtGui.QApplication.translate("Form", "Enabled", None, QtGui.QApplication.UnicodeUTF8))
        self.label_7.setText(QtGui.QApplication.translate("Form", "Servo 7", None, QtGui.QApplication.UnicodeUTF8))
        self.checkBox_7.setText(QtGui.QApplication.translate("Form", "Enabled", None, QtGui.QApplication.UnicodeUTF8))
        self.label_8.setText(QtGui.QApplication.translate("Form", "Servo 8", None, QtGui.QApplication.UnicodeUTF8))
        self.checkBox_8.setText(QtGui.QApplication.translate("Form", "Enabled", None, QtGui.QApplication.UnicodeUTF8))
        self.groupBox_2.setTitle(QtGui.QApplication.translate("Form", "Secuencia", None, QtGui.QApplication.UnicodeUTF8))
        self.tableWidget.clear()
        self.tableWidget.setColumnCount(0)
        self.tableWidget.setRowCount(0)
        self.pushButton.setText(QtGui.QApplication.translate("Form", "Cargar", None, QtGui.QApplication.UnicodeUTF8))
        self.pushButton_2.setText(QtGui.QApplication.translate("Form", "Guardar", None, QtGui.QApplication.UnicodeUTF8))

# ***
    def logCallback (self, msg):
        self.info.append (msg)

    def stateCallback (self, op, advance, total):
        if op == libStargate.WRITING_START:
            self.stateLabel.setText ('Writting...')
            self.stateLabel.repaint ()
            self.progressBar.setMaximum (total)
            self.progressBar.setValue (0)
            self.progressBar.repaint ()
        elif op == libStargate.WRITING_INC:
            self.progressBar.setValue (self.progressBar.value () + advance)
            self.progressBar.repaint ()
        if op == libStargate.WRITING_END:
            self.stateLabel.setText ('Waiting...')
            self.stateLabel.repaint ()
            self.progressBar.setValue (0)
            self.progressBar.repaint ()

    def checkServer (self):
        port = str (self.portEdit.text ())
        server = str (self.serverEdit.text ())
        if (server.lower () != 'sg-servos8' or self.__serverPort != port) and port:
            try:
                self.__server = libStargate.Servos8 (port, self.logCallback, self.stateCallback)
            except (libStargate.StargateError, libStargate.ComError), e:
                self.info.append ('Servos8: FAIL: %s' % str (e))
                return False
            else:
                self.serverEdit.setText ('sg-servos8')
                self.serverEdit.repaint ()
                self.__server.enable (0xFF)
                self.__server.position (1, self.horizontalSlider.value ())
                self.__server.position (2, self.horizontalSlider_2.value ())
                self.__server.position (3, self.horizontalSlider_3.value ())
                self.__server.position (4, self.horizontalSlider_4.value ())
                self.__server.position (5, self.horizontalSlider_5.value ())
                self.__server.position (6, self.horizontalSlider_6.value ())
                self.__server.position (7, self.horizontalSlider_7.value ())
                self.__server.position (8, self.horizontalSlider_8.value ())
                self.__serverPort = port
                return True

        return self.__server != None

    def __servo1 (self, value):
        if self.checkBox.isChecked () and self.checkServer ():
            self.__server.position (1, value)

    def __servo2 (self, value):
        if self.checkBox_2.isChecked () and self.checkServer ():
            self.__server.position (2, value)

    def __servo3 (self, value):
        if self.checkBox_3.isChecked () and self.checkServer ():
            self.__server.position (3, value)

    def __servo4 (self, value):
        if self.checkBox_4.isChecked () and self.checkServer ():
            self.__server.position (4, value)

    def __servo5 (self, value):
        if self.checkBox_5.isChecked () and self.checkServer ():
            self.__server.position (5, value)

    def __servo6 (self, value):
        if self.checkBox_6.isChecked () and self.checkServer ():
            self.__server.position (6, value)

    def __servo7 (self, value):
        if self.checkBox_7.isChecked () and self.checkServer ():
            self.__server.position (7, value)

    def __servo8 (self, value):
        if self.checkBox_8.isChecked () and self.checkServer ():
            self.__server.position (8, value)
# ***
