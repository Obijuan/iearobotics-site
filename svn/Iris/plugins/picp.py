# -*- coding: utf-8 -*-

# Form implementation generated from reading ui file 'picp.ui'
#
# Created: Wed Aug  1 12:29:24 2007
#      by: PyQt4 UI code generator 4.1
#
# WARNING! All changes made in this file will be lost!

import sys, libIris, libStargate # ***
from PyQt4 import QtCore, QtGui

class Ui_Form(object):
# ***
    def __init__ (self, info, progressBar, boxes):
        self.info = info
        self.progressBar = progressBar
        self.portEdit, self.serverEdit, self.stateLabel = boxes
# ***
    def setupUi(self, Form):
        Form.setObjectName("Form")
        Form.resize(QtCore.QSize(QtCore.QRect(0,0,211,192).size()).expandedTo(Form.minimumSizeHint()))

        self.vboxlayout = QtGui.QVBoxLayout(Form)
        self.vboxlayout.setMargin(9)
        self.vboxlayout.setSpacing(6)
        self.vboxlayout.setObjectName("vboxlayout")

        self.groupBox = QtGui.QGroupBox(Form)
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

        self.fileEdit = QtGui.QLineEdit(self.groupBox)
        self.fileEdit.setObjectName("fileEdit")
        self.hboxlayout.addWidget(self.fileEdit)
        self.vboxlayout1.addLayout(self.hboxlayout)

        self.slaveCheck = QtGui.QCheckBox(self.groupBox)
        self.slaveCheck.setObjectName("slaveCheck")
        self.vboxlayout1.addWidget(self.slaveCheck)
        self.vboxlayout.addWidget(self.groupBox)

        spacerItem = QtGui.QSpacerItem(20,40,QtGui.QSizePolicy.Minimum,QtGui.QSizePolicy.Expanding)
        self.vboxlayout.addItem(spacerItem)

        self.groupBox_3 = QtGui.QGroupBox(Form)
        self.groupBox_3.setObjectName("groupBox_3")

        self.vboxlayout2 = QtGui.QVBoxLayout(self.groupBox_3)
        self.vboxlayout2.setMargin(9)
        self.vboxlayout2.setSpacing(6)
        self.vboxlayout2.setObjectName("vboxlayout2")

        self.hboxlayout1 = QtGui.QHBoxLayout()
        self.hboxlayout1.setMargin(0)
        self.hboxlayout1.setSpacing(6)
        self.hboxlayout1.setObjectName("hboxlayout1")

        spacerItem1 = QtGui.QSpacerItem(40,20,QtGui.QSizePolicy.Expanding,QtGui.QSizePolicy.Minimum)
        self.hboxlayout1.addItem(spacerItem1)

        self.writeButton = QtGui.QPushButton(self.groupBox_3)
        self.writeButton.setObjectName("writeButton")
        self.hboxlayout1.addWidget(self.writeButton)

        spacerItem2 = QtGui.QSpacerItem(40,20,QtGui.QSizePolicy.Expanding,QtGui.QSizePolicy.Minimum)
        self.hboxlayout1.addItem(spacerItem2)
        self.vboxlayout2.addLayout(self.hboxlayout1)
        self.vboxlayout.addWidget(self.groupBox_3)

        self.retranslateUi(Form)
# ***
        QtCore.QObject.connect(self.writeButton,QtCore.SIGNAL("clicked()"),self.__write)
# ***
        # QtCore.QMetaObject.connectSlotsByName(Form) # ***

    def retranslateUi(self, Form):
        Form.setWindowTitle(QtGui.QApplication.translate("Form", "Form", None, QtGui.QApplication.UnicodeUTF8))
        self.groupBox.setTitle(QtGui.QApplication.translate("Form", "Data", None, QtGui.QApplication.UnicodeUTF8))
        self.label.setText(QtGui.QApplication.translate("Form", "File:", None, QtGui.QApplication.UnicodeUTF8))
        self.slaveCheck.setText(QtGui.QApplication.translate("Form", "Program slave Skypic", None, QtGui.QApplication.UnicodeUTF8))
        self.groupBox_3.setTitle(QtGui.QApplication.translate("Form", "Actions", None, QtGui.QApplication.UnicodeUTF8))
        self.writeButton.setText(QtGui.QApplication.translate("Form", "Write!", None, QtGui.QApplication.UnicodeUTF8))

# ***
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
        if op == libStargate.WRITING_END or op == libStargate.VERIFYING_END:
            self.stateLabel.setText ('Waiting...')
            self.stateLabel.repaint ()
            self.progressBar.setValue (0)
            self.progressBar.repaint ()
        elif op == libStargate.VERIFYING_START:
            self.stateLabel.setText ('Verifying...')
            self.stateLabel.repaint ()
            self.progressBar.setMaximum (total)
            self.progressBar.setValue (0)
            self.progressBar.repaint ()
        elif op == libStargate.VERIFYING_INC:
            self.progressBar.setValue (self.progressBar.value () + advance)
            self.progressBar.repaint ()

    def logCallback (self, msg):
        self.info.append (msg)

    def __write (self):
        self.fileEdit.setEnabled(False)
        self.slaveCheck.setEnabled(False)

        # Main thing
        file = str (self.fileEdit.text ())
        port = str (self.portEdit.text ())
        slave = self.slaveCheck.isChecked ()

        self.info.clear ()

        if file and port:
            if slave:
                try:
                    picp = libStargate.PicP (port, self.logCallback, self.stateCallback)
                except (libStargate.StargateError, libStargate.ComError), e:
                    self.info.append ('PicP: FAIL: %s' % str (e))
                else:
                    self.serverEdit.setText ('sg-picp')
                    self.serverEdit.repaint ()
                    try:
                        status = picp.writeProgram (file)
                    except (libStargate.StargateError, libStargate.ComError), e:
                        self.info.append ('Download: FAIL: %s' % str (e))
                    else:
                        if status:
                            self.info.append ('Download: OK')
                        else:
                            self.info.append ('Download: Verification FAIL')

            else:
                iris = libIris.Iris (port, logCallback = self.logCallback, stateCallback = self.stateCallback)
                try:
                    iris.download (file)
                except (libIris.IrisError, libIris.ReaderError), e:
                    self.info.append ('Download: FAIL: %s' % str (e))
                else:
                    self.serverEdit.setText (file)
                    self.info.append ('Download: OK')
        else:
            self.info.append ('You must enter file and port')

        self.fileEdit.setEnabled(True)
        self.slaveCheck.setEnabled(True)
# ***
