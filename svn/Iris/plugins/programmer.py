# -*- coding: utf-8 -*-

# Form implementation generated from reading ui file 'programmer.ui'
#
# Created: Thu Aug  2 22:34:36 2007
#      by: PyQt4 UI code generator 4.1
#
# WARNING! All changes made in this file will be lost!

import sys, os, pickle # ***
# ***
from string import join
# ***
from PyQt4 import QtCore, QtGui

# ***
functions = {'Rotar Der' : 'GirarDer',
             'Rotar Izq' : 'GirarIzq',
             'Girar Der' : 'GirarDer',
             'Girar Izq' : 'GirarIzq',
             'Led On'    : 'EncenderLed',
             'Led Off'   : 'ApagarLed',
             'CNY70_1'   : 'LeerSensor1',
             'CNY70_2'   : 'LeerSensor2',
             'CNY70_3'   : 'LeerSensor3',
             'CNY70_4'   : 'LeerSensor4',
             'Bumper_Izq': 'LeerBumperIzquierdo',
             'Bumper_Der': 'LeerBumperDerecho',
             'Pulsador'  : 'LeerPulsador'}

codes = {'Blanco' : 'BLANCO',
         'Negro'  : 'NEGRO',
         'Pulsado': 'PULSADO',
         'Suelto' : 'SIN_PULSAR'}
# ***

class Ui_Form(object):
# ***
    def __init__ (self, info, progressBar, boxes):
        self.info = info
        self.progressBar = progressBar
        self.portEdit, self.serverEdit, self.stateLabel = boxes
# ***
    def setupUi(self, Form):
        Form.setObjectName("Form")
        Form.resize(QtCore.QSize(QtCore.QRect(0,0,601,555).size()).expandedTo(Form.minimumSizeHint()))

        self.hboxlayout = QtGui.QHBoxLayout(Form)
        self.hboxlayout.setMargin(9)
        self.hboxlayout.setSpacing(6)
        self.hboxlayout.setObjectName("hboxlayout")

        self.groupBox_3 = QtGui.QGroupBox(Form)
        self.groupBox_3.setObjectName("groupBox_3")

        self.vboxlayout = QtGui.QVBoxLayout(self.groupBox_3)
        self.vboxlayout.setMargin(9)
        self.vboxlayout.setSpacing(6)
        self.vboxlayout.setObjectName("vboxlayout")

        self.treeWidget = QtGui.QTreeWidget(self.groupBox_3)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(7),QtGui.QSizePolicy.Policy(7))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.treeWidget.sizePolicy().hasHeightForWidth())
        self.treeWidget.setSizePolicy(sizePolicy)
        self.treeWidget.setObjectName("treeWidget")
        self.vboxlayout.addWidget(self.treeWidget)
        self.hboxlayout.addWidget(self.groupBox_3)

        self.vboxlayout1 = QtGui.QVBoxLayout()
        self.vboxlayout1.setMargin(0)
        self.vboxlayout1.setSpacing(6)
        self.vboxlayout1.setObjectName("vboxlayout1")

        self.groupBox_2 = QtGui.QGroupBox(Form)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(5),QtGui.QSizePolicy.Policy(5))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.groupBox_2.sizePolicy().hasHeightForWidth())
        self.groupBox_2.setSizePolicy(sizePolicy)
        self.groupBox_2.setMaximumSize(QtCore.QSize(220,16777215))
        self.groupBox_2.setObjectName("groupBox_2")

        self.vboxlayout2 = QtGui.QVBoxLayout(self.groupBox_2)
        self.vboxlayout2.setMargin(9)
        self.vboxlayout2.setSpacing(6)
        self.vboxlayout2.setObjectName("vboxlayout2")

        self.tabWidget = QtGui.QTabWidget(self.groupBox_2)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(5),QtGui.QSizePolicy.Policy(5))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.tabWidget.sizePolicy().hasHeightForWidth())
        self.tabWidget.setSizePolicy(sizePolicy)
        self.tabWidget.setObjectName("tabWidget")

        self.tab = QtGui.QWidget()
        self.tab.setObjectName("tab")

        self.vboxlayout3 = QtGui.QVBoxLayout(self.tab)
        self.vboxlayout3.setMargin(9)
        self.vboxlayout3.setSpacing(6)
        self.vboxlayout3.setObjectName("vboxlayout3")

        self.listWidget = QtGui.QListWidget(self.tab)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(5),QtGui.QSizePolicy.Policy(5))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.listWidget.sizePolicy().hasHeightForWidth())
        self.listWidget.setSizePolicy(sizePolicy)
        self.listWidget.setObjectName("listWidget")
        self.vboxlayout3.addWidget(self.listWidget)

        self.label_2 = QtGui.QLabel(self.tab)
        self.label_2.setObjectName("label_2")
        self.vboxlayout3.addWidget(self.label_2)

        self.hboxlayout1 = QtGui.QHBoxLayout()
        self.hboxlayout1.setMargin(0)
        self.hboxlayout1.setSpacing(6)
        self.hboxlayout1.setObjectName("hboxlayout1")

        self.lineEdit = QtGui.QLineEdit(self.tab)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(5),QtGui.QSizePolicy.Policy(0))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lineEdit.sizePolicy().hasHeightForWidth())
        self.lineEdit.setSizePolicy(sizePolicy)
        self.lineEdit.setObjectName("lineEdit")
        self.hboxlayout1.addWidget(self.lineEdit)

        spacerItem = QtGui.QSpacerItem(40,20,QtGui.QSizePolicy.Expanding,QtGui.QSizePolicy.Minimum)
        self.hboxlayout1.addItem(spacerItem)

        self.comboBox_2 = QtGui.QComboBox(self.tab)
        self.comboBox_2.setObjectName("comboBox_2")
        self.hboxlayout1.addWidget(self.comboBox_2)
        self.vboxlayout3.addLayout(self.hboxlayout1)
        self.tabWidget.addTab(self.tab,"")

        self.tab_2 = QtGui.QWidget()
        self.tab_2.setObjectName("tab_2")

        self.vboxlayout4 = QtGui.QVBoxLayout(self.tab_2)
        self.vboxlayout4.setMargin(9)
        self.vboxlayout4.setSpacing(6)
        self.vboxlayout4.setObjectName("vboxlayout4")

        self.hboxlayout2 = QtGui.QHBoxLayout()
        self.hboxlayout2.setMargin(0)
        self.hboxlayout2.setSpacing(6)
        self.hboxlayout2.setObjectName("hboxlayout2")

        spacerItem1 = QtGui.QSpacerItem(40,20,QtGui.QSizePolicy.Expanding,QtGui.QSizePolicy.Minimum)
        self.hboxlayout2.addItem(spacerItem1)

        self.label_3 = QtGui.QLabel(self.tab_2)
        self.label_3.setObjectName("label_3")
        self.hboxlayout2.addWidget(self.label_3)

        self.comboBox_3 = QtGui.QComboBox(self.tab_2)
        self.comboBox_3.setObjectName("comboBox_3")
        self.hboxlayout2.addWidget(self.comboBox_3)
        self.vboxlayout4.addLayout(self.hboxlayout2)

        self.listWidget_2 = QtGui.QListWidget(self.tab_2)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(5),QtGui.QSizePolicy.Policy(5))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.listWidget_2.sizePolicy().hasHeightForWidth())
        self.listWidget_2.setSizePolicy(sizePolicy)
        self.listWidget_2.setObjectName("listWidget_2")
        self.vboxlayout4.addWidget(self.listWidget_2)

        self.hboxlayout3 = QtGui.QHBoxLayout()
        self.hboxlayout3.setMargin(0)
        self.hboxlayout3.setSpacing(6)
        self.hboxlayout3.setObjectName("hboxlayout3")

        self.label = QtGui.QLabel(self.tab_2)
        self.label.setObjectName("label")
        self.hboxlayout3.addWidget(self.label)

        spacerItem2 = QtGui.QSpacerItem(40,20,QtGui.QSizePolicy.Expanding,QtGui.QSizePolicy.Minimum)
        self.hboxlayout3.addItem(spacerItem2)
        self.vboxlayout4.addLayout(self.hboxlayout3)

        self.hboxlayout4 = QtGui.QHBoxLayout()
        self.hboxlayout4.setMargin(0)
        self.hboxlayout4.setSpacing(6)
        self.hboxlayout4.setObjectName("hboxlayout4")

        self.comboBox = QtGui.QComboBox(self.tab_2)
        self.comboBox.setObjectName("comboBox")
        self.hboxlayout4.addWidget(self.comboBox)

        spacerItem3 = QtGui.QSpacerItem(40,20,QtGui.QSizePolicy.Expanding,QtGui.QSizePolicy.Minimum)
        self.hboxlayout4.addItem(spacerItem3)
        self.vboxlayout4.addLayout(self.hboxlayout4)
        self.tabWidget.addTab(self.tab_2,"")
        self.vboxlayout2.addWidget(self.tabWidget)

        self.hboxlayout5 = QtGui.QHBoxLayout()
        self.hboxlayout5.setMargin(0)
        self.hboxlayout5.setSpacing(6)
        self.hboxlayout5.setObjectName("hboxlayout5")

        self.pushButton = QtGui.QPushButton(self.groupBox_2)
        self.pushButton.setObjectName("pushButton")
        self.hboxlayout5.addWidget(self.pushButton)

        spacerItem4 = QtGui.QSpacerItem(40,20,QtGui.QSizePolicy.Expanding,QtGui.QSizePolicy.Minimum)
        self.hboxlayout5.addItem(spacerItem4)

        self.pushButton_2 = QtGui.QPushButton(self.groupBox_2)
        self.pushButton_2.setObjectName("pushButton_2")
        self.hboxlayout5.addWidget(self.pushButton_2)
        self.vboxlayout2.addLayout(self.hboxlayout5)
        self.vboxlayout1.addWidget(self.groupBox_2)

        spacerItem5 = QtGui.QSpacerItem(121,16,QtGui.QSizePolicy.Minimum,QtGui.QSizePolicy.Expanding)
        self.vboxlayout1.addItem(spacerItem5)

        self.groupBox = QtGui.QGroupBox(Form)
        self.groupBox.setMaximumSize(QtCore.QSize(220,16777215))
        self.groupBox.setObjectName("groupBox")

        self.vboxlayout5 = QtGui.QVBoxLayout(self.groupBox)
        self.vboxlayout5.setMargin(9)
        self.vboxlayout5.setSpacing(6)
        self.vboxlayout5.setObjectName("vboxlayout5")

        self.hboxlayout6 = QtGui.QHBoxLayout()
        self.hboxlayout6.setMargin(0)
        self.hboxlayout6.setSpacing(6)
        self.hboxlayout6.setObjectName("hboxlayout6")

        self.pushButton_3 = QtGui.QPushButton(self.groupBox)
        self.pushButton_3.setObjectName("pushButton_3")
        self.hboxlayout6.addWidget(self.pushButton_3)

        spacerItem6 = QtGui.QSpacerItem(40,20,QtGui.QSizePolicy.Expanding,QtGui.QSizePolicy.Minimum)
        self.hboxlayout6.addItem(spacerItem6)
        self.vboxlayout5.addLayout(self.hboxlayout6)

        self.line = QtGui.QFrame(self.groupBox)
        self.line.setFrameShape(QtGui.QFrame.HLine)
        self.line.setFrameShadow(QtGui.QFrame.Sunken)
        self.line.setObjectName("line")
        self.vboxlayout5.addWidget(self.line)

        self.vboxlayout6 = QtGui.QVBoxLayout()
        self.vboxlayout6.setMargin(0)
        self.vboxlayout6.setSpacing(6)
        self.vboxlayout6.setObjectName("vboxlayout6")

        self.pushButton_4 = QtGui.QPushButton(self.groupBox)
        self.pushButton_4.setObjectName("pushButton_4")
        self.vboxlayout6.addWidget(self.pushButton_4)

        self.lineEdit_2 = QtGui.QLineEdit(self.groupBox)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(5),QtGui.QSizePolicy.Policy(0))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lineEdit_2.sizePolicy().hasHeightForWidth())
        self.lineEdit_2.setSizePolicy(sizePolicy)
        self.lineEdit_2.setObjectName("lineEdit_2")
        self.vboxlayout6.addWidget(self.lineEdit_2)
        self.vboxlayout5.addLayout(self.vboxlayout6)

        self.line_2 = QtGui.QFrame(self.groupBox)
        self.line_2.setFrameShape(QtGui.QFrame.HLine)
        self.line_2.setFrameShadow(QtGui.QFrame.Sunken)
        self.line_2.setObjectName("line_2")
        self.vboxlayout5.addWidget(self.line_2)

        self.vboxlayout7 = QtGui.QVBoxLayout()
        self.vboxlayout7.setMargin(0)
        self.vboxlayout7.setSpacing(6)
        self.vboxlayout7.setObjectName("vboxlayout7")

        self.hboxlayout7 = QtGui.QHBoxLayout()
        self.hboxlayout7.setMargin(0)
        self.hboxlayout7.setSpacing(6)
        self.hboxlayout7.setObjectName("hboxlayout7")

        self.pushButton_6 = QtGui.QPushButton(self.groupBox)
        self.pushButton_6.setObjectName("pushButton_6")
        self.hboxlayout7.addWidget(self.pushButton_6)

        self.pushButton_5 = QtGui.QPushButton(self.groupBox)
        self.pushButton_5.setObjectName("pushButton_5")
        self.hboxlayout7.addWidget(self.pushButton_5)
        self.vboxlayout7.addLayout(self.hboxlayout7)

        self.lineEdit_3 = QtGui.QLineEdit(self.groupBox)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(5),QtGui.QSizePolicy.Policy(0))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.lineEdit_3.sizePolicy().hasHeightForWidth())
        self.lineEdit_3.setSizePolicy(sizePolicy)
        self.lineEdit_3.setObjectName("lineEdit_3")
        self.vboxlayout7.addWidget(self.lineEdit_3)
        self.vboxlayout5.addLayout(self.vboxlayout7)
        self.vboxlayout1.addWidget(self.groupBox)
        self.hboxlayout.addLayout(self.vboxlayout1)

        self.retranslateUi(Form)
        self.tabWidget.setCurrentIndex(0)
# ***
        QtCore.QObject.connect(self.pushButton,QtCore.SIGNAL("clicked()"),self.__add)
        QtCore.QObject.connect(self.pushButton_2,QtCore.SIGNAL("clicked()"),self.__del)
        QtCore.QObject.connect(self.pushButton_4,QtCore.SIGNAL("clicked()"),self.__generateProgram)
        QtCore.QObject.connect(self.pushButton_6,QtCore.SIGNAL("clicked()"),self.__load)
        QtCore.QObject.connect(self.pushButton_5,QtCore.SIGNAL("clicked()"),self.__save)
# ***
        # QtCore.QMetaObject.connectSlotsByName(Form) # ***

    def retranslateUi(self, Form):
        Form.setWindowTitle(QtGui.QApplication.translate("Form", "Form", None, QtGui.QApplication.UnicodeUTF8))
        self.groupBox_3.setTitle(QtGui.QApplication.translate("Form", "Programa", None, QtGui.QApplication.UnicodeUTF8))
        self.treeWidget.headerItem().setText(0,QtGui.QApplication.translate("Form", "Tipo", None, QtGui.QApplication.UnicodeUTF8))
        self.treeWidget.headerItem().setText(1,QtGui.QApplication.translate("Form", "Comando", None, QtGui.QApplication.UnicodeUTF8))
        self.groupBox_2.setTitle(QtGui.QApplication.translate("Form", "Comandos", None, QtGui.QApplication.UnicodeUTF8))
        self.listWidget.clear()

        item = QtGui.QListWidgetItem(self.listWidget)
        item.setText(QtGui.QApplication.translate("Form", "Avanzar", None, QtGui.QApplication.UnicodeUTF8))

        item1 = QtGui.QListWidgetItem(self.listWidget)
        item1.setText(QtGui.QApplication.translate("Form", "Retroceder", None, QtGui.QApplication.UnicodeUTF8))

        item2 = QtGui.QListWidgetItem(self.listWidget)
        item2.setText(QtGui.QApplication.translate("Form", "Parar", None, QtGui.QApplication.UnicodeUTF8))

        item3 = QtGui.QListWidgetItem(self.listWidget)
        item3.setText(QtGui.QApplication.translate("Form", "Rotar Der", None, QtGui.QApplication.UnicodeUTF8))

        item4 = QtGui.QListWidgetItem(self.listWidget)
        item4.setText(QtGui.QApplication.translate("Form", "Rotar Izq", None, QtGui.QApplication.UnicodeUTF8))

        item5 = QtGui.QListWidgetItem(self.listWidget)
        item5.setText(QtGui.QApplication.translate("Form", "Girar Der", None, QtGui.QApplication.UnicodeUTF8))

        item6 = QtGui.QListWidgetItem(self.listWidget)
        item6.setText(QtGui.QApplication.translate("Form", "Girar Izq", None, QtGui.QApplication.UnicodeUTF8))

        item7 = QtGui.QListWidgetItem(self.listWidget)
        item7.setText(QtGui.QApplication.translate("Form", "Led On", None, QtGui.QApplication.UnicodeUTF8))

        item8 = QtGui.QListWidgetItem(self.listWidget)
        item8.setText(QtGui.QApplication.translate("Form", "Led Off", None, QtGui.QApplication.UnicodeUTF8))

        item9 = QtGui.QListWidgetItem(self.listWidget)
        item9.setText(QtGui.QApplication.translate("Form", "Pausa", None, QtGui.QApplication.UnicodeUTF8))
        self.label_2.setText(QtGui.QApplication.translate("Form", "Duración:", None, QtGui.QApplication.UnicodeUTF8))
        self.lineEdit.setText(QtGui.QApplication.translate("Form", "5", None, QtGui.QApplication.UnicodeUTF8))
        self.comboBox_2.addItem(QtGui.QApplication.translate("Form", "Ilimitado", None, QtGui.QApplication.UnicodeUTF8))
        self.comboBox_2.addItem(QtGui.QApplication.translate("Form", "Segundos", None, QtGui.QApplication.UnicodeUTF8))
        self.tabWidget.setTabText(self.tabWidget.indexOf(self.tab), QtGui.QApplication.translate("Form", "Actuadores", None, QtGui.QApplication.UnicodeUTF8))
        self.label_3.setText(QtGui.QApplication.translate("Form", "Tipo:", None, QtGui.QApplication.UnicodeUTF8))
        self.comboBox_3.addItem(QtGui.QApplication.translate("Form", "Si / No", None, QtGui.QApplication.UnicodeUTF8))
        self.comboBox_3.addItem(QtGui.QApplication.translate("Form", "Bucle", None, QtGui.QApplication.UnicodeUTF8))
        self.listWidget_2.clear()

        item9 = QtGui.QListWidgetItem(self.listWidget_2)
        item9.setText(QtGui.QApplication.translate("Form", "CNY70_1", None, QtGui.QApplication.UnicodeUTF8))

        item10 = QtGui.QListWidgetItem(self.listWidget_2)
        item10.setText(QtGui.QApplication.translate("Form", "CNY70_2", None, QtGui.QApplication.UnicodeUTF8))

        item11 = QtGui.QListWidgetItem(self.listWidget_2)
        item11.setText(QtGui.QApplication.translate("Form", "CNY70_3", None, QtGui.QApplication.UnicodeUTF8))

        item12 = QtGui.QListWidgetItem(self.listWidget_2)
        item12.setText(QtGui.QApplication.translate("Form", "CNY70_4", None, QtGui.QApplication.UnicodeUTF8))

        item13 = QtGui.QListWidgetItem(self.listWidget_2)
        item13.setText(QtGui.QApplication.translate("Form", "Bumper_Izq", None, QtGui.QApplication.UnicodeUTF8))

        item14 = QtGui.QListWidgetItem(self.listWidget_2)
        item14.setText(QtGui.QApplication.translate("Form", "Bumper_Der", None, QtGui.QApplication.UnicodeUTF8))

        item15 = QtGui.QListWidgetItem(self.listWidget_2)
        item15.setText(QtGui.QApplication.translate("Form", "Pulsador", None, QtGui.QApplication.UnicodeUTF8))

        item16 = QtGui.QListWidgetItem(self.listWidget_2)
        item16.setText(QtGui.QApplication.translate("Form", "Infinito", None, QtGui.QApplication.UnicodeUTF8))
        self.label.setText(QtGui.QApplication.translate("Form", "Estado:", None, QtGui.QApplication.UnicodeUTF8))
        self.comboBox.addItem(QtGui.QApplication.translate("Form", "Blanco / Pulsado", None, QtGui.QApplication.UnicodeUTF8))
        self.comboBox.addItem(QtGui.QApplication.translate("Form", "Negro / Suelto", None, QtGui.QApplication.UnicodeUTF8))
        self.tabWidget.setTabText(self.tabWidget.indexOf(self.tab_2), QtGui.QApplication.translate("Form", "Condiciones", None, QtGui.QApplication.UnicodeUTF8))
        self.pushButton.setText(QtGui.QApplication.translate("Form", "Agregar", None, QtGui.QApplication.UnicodeUTF8))
        self.pushButton_2.setText(QtGui.QApplication.translate("Form", "Eliminar", None, QtGui.QApplication.UnicodeUTF8))
        self.groupBox.setTitle(QtGui.QApplication.translate("Form", "Acciones", None, QtGui.QApplication.UnicodeUTF8))
        self.pushButton_3.setText(QtGui.QApplication.translate("Form", "Simular", None, QtGui.QApplication.UnicodeUTF8))
        self.pushButton_4.setText(QtGui.QApplication.translate("Form", "Generar", None, QtGui.QApplication.UnicodeUTF8))
        self.lineEdit_2.setText(QtGui.QApplication.translate("Form", "fichero.hex", None, QtGui.QApplication.UnicodeUTF8))
        self.pushButton_6.setText(QtGui.QApplication.translate("Form", "Cargar", None, QtGui.QApplication.UnicodeUTF8))
        self.pushButton_5.setText(QtGui.QApplication.translate("Form", "Guardar", None, QtGui.QApplication.UnicodeUTF8))
        self.lineEdit_3.setText(QtGui.QApplication.translate("Form", "fichero.prg", None, QtGui.QApplication.UnicodeUTF8))

# ***
    def __save (self):
        program = self.__getProgram (self.treeWidget)

        fileName = str (self.lineEdit_3.text ())
        fd = open (fileName, 'wb')

        pickle.dump (program, fd)

        fd.close ()

        self.info.append ('Program saved in "%s"' % fileName)

    def __load (self):
        fileName = str (self.lineEdit_3.text ())
        try:
            fd = open (fileName, 'rb')
        except IOError:
            self.info.append ('File "%s" not found' % fileName)
            return

        program = pickle.load (fd)

        fd.close ()

        self.__putProgram (program)

        self.info.append ('Program loaded from "%s"' % fileName)

    def __putProgram (self, program):
        for i in xrange (self.treeWidget.topLevelItemCount ()):
            self.treeWidget.takeTopLevelItem (0)

        self.__putNode (program, self.treeWidget)

    def __putNode (self, program, item):
        if item == self.treeWidget:
            item = None

        for type, param, subprogram in program:
            if type == 'Si':
                # Se crean 3 nodos (Si, Si No, Fin Si / No)
                element = self.__newTreeItem ('Si', param, item)
                self.__putNode (subprogram [0], element)
                element = self.__newTreeItem ('Si No', '', item)
                self.__putNode (subprogram [1], element)
                self.__newTreeItem ('Fin Si / No', '', item)
            elif type == 'Mientras':
                element = self.__newTreeItem ('Mientras', param, item)
                self.__putNode (subprogram, element)
                self.__newTreeItem ('Fin Bucle', '', item)
            else:
                self.__newTreeItem (type, param, item)

    def __getProgram (self, item):
        program = []
        if item == self.treeWidget:
            childs = item.topLevelItemCount ()
            for i in xrange (childs):
                element = item.topLevelItem (i)
                type = str (element.text (0))
                if type == 'Si No' or type == 'Fin Si / No' or type == 'Fin Bucle':
                    continue
                elif type == 'Si':
                    cond = str (element.text (1))
                    subprogram0 = self.__getProgram (element) [2]
                    subprogram1 = self.__getProgram (item.topLevelItem (i + 1)) [2]
                    if subprogram0 or subprogram1:
                        program.append ((type, cond, (subprogram0, subprogram1)))
                else:
                    subprogram = self.__getProgram (element)
                    if subprogram:
                        program.append (subprogram)

            return program
        else:
            childs = item.childCount ()
            item0, item1 = str (item.text (0)), str (item.text (1))
            if childs:
                for i in xrange (childs):
                    element = item.child (i)
                    type = str (element.text (0))
                    if type == 'Si No' or type == 'Fin Si / No' or type == 'Fin Bucle':
                        continue
                    elif type == 'Si':
                        cond = str (element.text (1))
                        subprogram0 = self.__getProgram (element) [2]
                        subprogram1 = self.__getProgram (item.child (i + 1)) [2]
                        if subprogram0 or subprogram1:
                            program.append ((type, cond, (subprogram0, subprogram1)))
                    else:
                        subprogram = self.__getProgram (element)
                        if subprogram:
                            program.append (subprogram)

            return (item0, item1, program)

    def __generate (self, program, fd, level):
        # print program
        tabulation = '    ' * level
        for type, param, subprogram in program:
            if type == 'Si':
                param1, param2 = param.split ()
                if subprogram [0]:
                    print >> fd, '%sif (%s () == %s) {' % (tabulation, functions.get (param1, param1), codes.get (param2, param2))
                    self.__generate (subprogram [0], fd, level + 1)
                if subprogram [1]:
                    if subprogram [0]:
                        print >> fd, '%s} else {' % tabulation
                    else:
                        print >> fd, '%sif (!(%s () == %s)) {' % (tabulation, functions.get (param1, param1), codes.get (param2, param2))
                    self.__generate (subprogram [1], fd, level + 1)
                if subprogram [0] or subprogram [1]:
                    print >> fd, '%s}' % tabulation
                    print >> fd
            elif type == 'Mientras':
                try:
                    cond = param.split ()
                    cond = '%s () == %s' % (functions.get (cond [0], cond [0]), codes.get (cond [1], cond [1]))
                except IndexError:
                    cond = '1'
                print >> fd, '%swhile (%s) {' % (tabulation, cond)
                self.__generate (subprogram, fd, level + 1)
                print >> fd, '%s}' % tabulation
                print >> fd
            else:
                params = param.split ()
                if len (params) == 1:
                    print >> fd, '%s%s ();' % (tabulation, functions.get (type, type))
                else:
                    if type != 'Pausa':
                        print >> fd, '%sbackup = PORTB;' % tabulation
                        print >> fd, '%s%s ();' % (tabulation, functions.get (type, type))
                    pausa = float (params [0])
                    pausa0 = int (pausa)
                    pausa1 = int ((pausa - pausa0) * 100)
                    print >> fd, '%sPausaTiempo (%s, %s);' % (tabulation, pausa0, pausa1)

                    if type != 'Pausa':
                        print >> fd, '%sPORTB = backup;' % tabulation

    def __generateProgram (self):
        program = self.__getProgram (self.treeWidget)

        fileName = str (self.lineEdit_2.text ())
        name = join (fileName.split ('.') [:-1])

        fd = open ('%s.c' % name, 'w')

        print >> fd, """/*
Fichero autogenerado por Iris - Módulo programmer
*/

#include "libreria_skybot.h"

//----------------------------
//- Comienzo del programa  
//----------------------------

void main(void)
{
	// Variable para recuperar estados
	unsigned int backup = 0x00;

	// Configuramos el PIC16f876a para 
	// adaptarse al Robot Skybot
	ConfigurarSkybot();
"""

        self.__generate (program, fd, 1)

        print >> fd, '}'

        fd.close ()

        self.info.append ('Program "%s.c" generated succesfully' % name)

        os.system ('sdcc -Wl-m -Wl-ainhx8m -mpic14 -p16f876a -c %s.c' % name)
        if not os.path.isfile ('libreria_skybot.o'):
            if os.path.isfile ('libreria_skybot.h') and os.path.isfile ('libreria_skybot.c'):
                os.system ('sdcc -Wl-m -Wl-ainhx8m -mpic14 -p16f876a -c libreria_skybot.c')
                self.info.append ('Library "libreria_skybot.c/h" compiled')
            else:
                self.info.append ('File/s "libreria_skybot.c/h" not found/s')
                return

        if not os.path.isfile ('delay0.o'):
            if os.path.isfile ('delay0.h') and os.path.isfile ('delay0.c'):
                os.system ('sdcc -Wl-m -Wl-ainhx8m -mpic14 -p16f876a -c delay0.c')
                self.info.append ('Library "delay0.c/h" compiled')
            else:
                self.info.append ('File/s "delay0.c/h" not found/s')
                return

        os.system ('sdcc -Wl-m -Wl-ainhx8m -mpic14 -p16f876a -o %s %s.o libreria_skybot.o delay0.o' % (fileName, name))

        self.info.append ('Program "%s.c" compiled into "%s"' % (name, fileName))

    def __newTreeItem (self, type, command, item):
        index = None

        if item:
            code = item.text (0)
        else:
            code = 'None'

        if code != 'Si' and code != 'Si No' and code != 'Mientras' and code != 'None':
            parent = item.parent ()
            if parent:
                index = parent.indexOfChild (item) + 1
            else:
                index = self.treeWidget.indexOfTopLevelItem (item) + 1
            if type == 'Si No' or type == 'Fin Bucle':
                index += 1
            elif type == 'Fin Si / No':
                index += 2
        else:
            if item:
                parent = item
                if type != 'Fin Si / No' and type != 'Si No' and type != 'Fin Bucle':
                    index = 0
            else:
                parent = self.treeWidget

        if index != None:
            element = QtGui.QTreeWidgetItem ()
        else:
            element = QtGui.QTreeWidgetItem (parent)

        element.setText (0, type)
        element.setText (1, command)

        if index != None:
            if parent:
                parent.insertChild (index, element)
            else:
                self.treeWidget.insertTopLevelItem (index, element)

        if parent and parent != self.treeWidget and not self.treeWidget.isItemExpanded (parent):
            self.treeWidget.setItemExpanded (parent, True)

        self.treeWidget.resizeColumnToContents (0)

        if type != 'Si No' and type != 'Fin Si / No' and type != 'Fin Bucle':
            self.treeWidget.setCurrentItem (element)

        return element

    def __add (self):
        item = self.treeWidget.currentItem ()

        if not item and self.treeWidget.topLevelItemCount ():
            item = self.treeWidget.topLevelItem (self.treeWidget.topLevelItemCount ())

        if self.tabWidget.currentIndex () == 0:
            element = self.listWidget.currentItem ()
            if element:
                element = element.text ()
            else:
                self.info.append ('Selecciona un actuador')
                return
            quantity = self.lineEdit.text ().replace (',', '.')
            type = self.comboBox_2.itemText (self.comboBox_2.currentIndex ())
            if element == 'Pausa':
                if type == 'Ilimitado':
                    self.info.append ('No se permiten pausas infinitas')
                    return
                else:
                    try:
                        tmp = float (quantity)
                    except:
                        self.info.append ('"%s" no es un tiempo decimal' % quantity)
                        return
            if type != 'Ilimitado':
                 type = '%s %s' % (quantity, type)
            self.__newTreeItem (element, type, item)
        else:
            element = self.listWidget_2.currentItem ()
            if element:
                element = element.text ()
            else:
                self.info.append ('Selecciona un sensor')
                return
            type = self.comboBox.itemText (self.comboBox.currentIndex ())
            condition = self.comboBox_3.itemText (self.comboBox_3.currentIndex ())
            if condition != 'Bucle' and element == 'Infinito':
                self.info.append ('No se puede realizar un Si / No infinito')
                return
            if element [:5] == 'CNY70':
                type = str (type).split () [0]
            else:
                type = str (type).split () [2]

            if condition == 'Si / No':
                self.__newTreeItem ('Si', '%s %s' % (element, type), item)
                self.__newTreeItem ('Si No', '', item)
                self.__newTreeItem ('Fin Si / No', '', item)
            else:
                if element == 'Infinito':
                    self.__newTreeItem ('Mientras', element, item)
                else:
                    self.__newTreeItem ('Mientras', '%s %s' % (element, type), item)
                self.__newTreeItem ('Fin Bucle', '', item)

    def __del (self):
        item = self.treeWidget.currentItem ()
        if not item:
            self.info.append ('Debe seleccionar un nodo a eliminar')
            return

        parent = item.parent ()
        type = item.text (0)

        if type == 'Si':
            offsets = [0, 0, 0]
        elif type == 'Si No':
            offsets = [-1, -1, -1]
        elif type == 'Mientras':
            offsets = [0, 0]
        elif type == 'Fin Si / No':
            offsets = [-2, -2, -2]
        elif type == 'Fin Bucle':
            offsets = [-1, -1]
        else:
            offsets = [0]

        if parent:
            index = parent.indexOfChild (item)
            type = item.text (0)

            for offset in offsets:
                parent.takeChild (index + offset)

        else:
            index = self.treeWidget.indexOfTopLevelItem (item)

            for offset in offsets:
                self.treeWidget.takeTopLevelItem (index + offset)
# ***
