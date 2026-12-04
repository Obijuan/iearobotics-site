# -*- coding: utf-8 -*-

# Form implementation generated from reading ui file 'iris2.ui'
#
# Created: Thu Aug  2 02:34:18 2007
#      by: PyQt4 UI code generator 4.1
#
# WARNING! All changes made in this file will be lost!

import sys, os # ***
from PyQt4 import QtCore, QtGui

# ***
curdir = os.path.dirname(__file__)
plugindir = os.path.join(curdir, 'plugins')
plugins = []

if os.path.isdir(plugindir):
        # import all plugins
        sys.path.insert(0, plugindir)
        for file in os.listdir(plugindir):
            if file[-3:] == '.py':
                try:
                    imported = __import__ (file[:-3])
                except:
                    print >> sys.stderr, 'No se puede cargar el módulo "%s".' % file[:-3]
                    raise
                    continue
                else:
                    print 'Módulo "%s" cargado!' % file[:-3]
                    plugins.append ((imported, file [:-3]))
# ***

class Ui_MainWindow(object):
    def setupUi(self, MainWindow):
        MainWindow.setObjectName("MainWindow")
        MainWindow.resize(QtCore.QSize(QtCore.QRect(0,0,638,679).size()).expandedTo(MainWindow.minimumSizeHint()))
        MainWindow.setWindowIcon(QtGui.QIcon("iris_icon.svg"))

        self.centralwidget = QtGui.QWidget(MainWindow)
        self.centralwidget.setObjectName("centralwidget")

        self.vboxlayout = QtGui.QVBoxLayout(self.centralwidget)
        self.vboxlayout.setMargin(9)
        self.vboxlayout.setSpacing(6)
        self.vboxlayout.setObjectName("vboxlayout")

        self.hboxlayout = QtGui.QHBoxLayout()
        self.hboxlayout.setMargin(0)
        self.hboxlayout.setSpacing(6)
        self.hboxlayout.setObjectName("hboxlayout")

        self.tabWidget = QtGui.QTabWidget(self.centralwidget)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(7),QtGui.QSizePolicy.Policy(7))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.tabWidget.sizePolicy().hasHeightForWidth())
        self.tabWidget.setSizePolicy(sizePolicy)
        self.tabWidget.setObjectName("tabWidget")

# ***
#         self.tab = QtGui.QWidget()
#         self.tab.setObjectName("tab")
#         self.tabWidget.addTab(self.tab,"")
#         self.hboxlayout.addWidget(self.tabWidget)
# ***

        self.dockWidget = QtGui.QDockWidget(self.centralwidget)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(4),QtGui.QSizePolicy.Policy(7))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.dockWidget.sizePolicy().hasHeightForWidth())
        self.dockWidget.setSizePolicy(sizePolicy)
        self.dockWidget.setFeatures(QtGui.QDockWidget.DockWidgetFloatable|QtGui.QDockWidget.DockWidgetMovable|QtGui.QDockWidget.NoDockWidgetFeatures)
        self.dockWidget.setAllowedAreas(QtCore.Qt.RightDockWidgetArea)
        self.dockWidget.setObjectName("dockWidget")

        self.dockWidgetContents = QtGui.QWidget(self.dockWidget)
        self.dockWidgetContents.setObjectName("dockWidgetContents")

        self.vboxlayout1 = QtGui.QVBoxLayout(self.dockWidgetContents)
        self.vboxlayout1.setMargin(9)
        self.vboxlayout1.setSpacing(6)
        self.vboxlayout1.setObjectName("vboxlayout1")

        self.groupBox = QtGui.QGroupBox(self.dockWidgetContents)
        self.groupBox.setObjectName("groupBox")

        self.hboxlayout1 = QtGui.QHBoxLayout(self.groupBox)
        self.hboxlayout1.setMargin(9)
        self.hboxlayout1.setSpacing(6)
        self.hboxlayout1.setObjectName("hboxlayout1")

        self.label_2 = QtGui.QLabel(self.groupBox)
        self.label_2.setObjectName("label_2")
        self.hboxlayout1.addWidget(self.label_2)

        self.fileEdit = QtGui.QLineEdit(self.groupBox)
        self.fileEdit.setObjectName("fileEdit")
        self.hboxlayout1.addWidget(self.fileEdit)

        self.label_3 = QtGui.QLabel(self.groupBox)
        self.label_3.setObjectName("label_3")
        self.hboxlayout1.addWidget(self.label_3)

        self.fileEdit_2 = QtGui.QLineEdit(self.groupBox)
        self.fileEdit_2.setEnabled(False)
        self.fileEdit_2.setObjectName("fileEdit_2")
        self.hboxlayout1.addWidget(self.fileEdit_2)
        self.vboxlayout1.addWidget(self.groupBox)

        self.groupBox_2 = QtGui.QGroupBox(self.dockWidgetContents)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(1),QtGui.QSizePolicy.Policy(5))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.groupBox_2.sizePolicy().hasHeightForWidth())
        self.groupBox_2.setSizePolicy(sizePolicy)
        self.groupBox_2.setObjectName("groupBox_2")

        self.vboxlayout2 = QtGui.QVBoxLayout(self.groupBox_2)
        self.vboxlayout2.setMargin(9)
        self.vboxlayout2.setSpacing(6)
        self.vboxlayout2.setObjectName("vboxlayout2")

        self.info = QtGui.QTextEdit(self.groupBox_2)
        self.info.setEnabled(True)

        sizePolicy = QtGui.QSizePolicy(QtGui.QSizePolicy.Policy(7),QtGui.QSizePolicy.Policy(7))
        sizePolicy.setHorizontalStretch(0)
        sizePolicy.setVerticalStretch(0)
        sizePolicy.setHeightForWidth(self.info.sizePolicy().hasHeightForWidth())
        self.info.setSizePolicy(sizePolicy)
        self.info.setMaximumSize(QtCore.QSize(350,16777215))
        self.info.setLineWrapMode(QtGui.QTextEdit.NoWrap)
        self.info.setReadOnly(True)
        self.info.setObjectName("info")
        self.vboxlayout2.addWidget(self.info)
        self.vboxlayout1.addWidget(self.groupBox_2)

        self.groupBox_4 = QtGui.QGroupBox(self.dockWidgetContents)
        self.groupBox_4.setObjectName("groupBox_4")

        self.vboxlayout3 = QtGui.QVBoxLayout(self.groupBox_4)
        self.vboxlayout3.setMargin(9)
        self.vboxlayout3.setSpacing(6)
        self.vboxlayout3.setObjectName("vboxlayout3")

        self.progressBar_2 = QtGui.QProgressBar(self.groupBox_4)
        self.progressBar_2.setProperty("value",QtCore.QVariant(0))
        self.progressBar_2.setTextVisible(True)
        self.progressBar_2.setOrientation(QtCore.Qt.Horizontal)
        self.progressBar_2.setTextDirection(QtGui.QProgressBar.TopToBottom)
        self.progressBar_2.setObjectName("progressBar_2")
        self.vboxlayout3.addWidget(self.progressBar_2)

        self.hboxlayout2 = QtGui.QHBoxLayout()
        self.hboxlayout2.setMargin(0)
        self.hboxlayout2.setSpacing(6)
        self.hboxlayout2.setObjectName("hboxlayout2")

        self.label_4 = QtGui.QLabel(self.groupBox_4)
        self.label_4.setObjectName("label_4")
        self.hboxlayout2.addWidget(self.label_4)

# ***
        self.tabs = []
        self.widgets = []
        for i, (imported, plugin) in enumerate (plugins):
            self.tabs.append (QtGui.QWidget())
            self.tabs [-1].setObjectName('tab%d' % i)
            self.tabWidget.addTab(self.tabs [-1],"")
            widgetUI = imported.Ui_Form (self.info, self.progressBar_2, (self.fileEdit, self.fileEdit_2, self.label_4))
            widgetUI.setupUi (self.tabs [-1])
            self.widgets.append (widgetUI)

        self.hboxlayout.addWidget(self.tabWidget)
# ***

        spacerItem = QtGui.QSpacerItem(40,20,QtGui.QSizePolicy.Expanding,QtGui.QSizePolicy.Minimum)
        self.hboxlayout2.addItem(spacerItem)
        self.vboxlayout3.addLayout(self.hboxlayout2)
        self.vboxlayout1.addWidget(self.groupBox_4)
        self.dockWidget.setWidget(self.dockWidgetContents)
        self.hboxlayout.addWidget(self.dockWidget)
        self.vboxlayout.addLayout(self.hboxlayout)

        self.line = QtGui.QFrame(self.centralwidget)
        self.line.setFrameShape(QtGui.QFrame.HLine)
        self.line.setFrameShadow(QtGui.QFrame.Sunken)
        self.line.setObjectName("line")
        self.vboxlayout.addWidget(self.line)

        self.hboxlayout3 = QtGui.QHBoxLayout()
        self.hboxlayout3.setMargin(0)
        self.hboxlayout3.setSpacing(6)
        self.hboxlayout3.setObjectName("hboxlayout3")

        self.label = QtGui.QLabel(self.centralwidget)
        self.label.setObjectName("label")
        self.hboxlayout3.addWidget(self.label)

        spacerItem1 = QtGui.QSpacerItem(40,20,QtGui.QSizePolicy.Expanding,QtGui.QSizePolicy.Minimum)
        self.hboxlayout3.addItem(spacerItem1)
        self.vboxlayout.addLayout(self.hboxlayout3)
        MainWindow.setCentralWidget(self.centralwidget)

        self.retranslateUi(MainWindow)
        self.tabWidget.setCurrentIndex(0)
        QtCore.QObject.connect(self.tabWidget,QtCore.SIGNAL("currentChanged(int)"),self.info.clear)
        # QtCore.QMetaObject.connectSlotsByName(MainWindow) # ***

    def retranslateUi(self, MainWindow):
        MainWindow.setWindowTitle(QtGui.QApplication.translate("MainWindow", "Iris", None, QtGui.QApplication.UnicodeUTF8))
# ***
        for i, (imported, plugin) in enumerate (plugins):
            self.tabWidget.setTabText(self.tabWidget.indexOf(self.tabs[i]), QtGui.QApplication.translate("MainWindow", plugin, None, QtGui.QApplication.UnicodeUTF8))
#         self.tabWidget.setTabText(self.tabWidget.indexOf(self.tab), QtGui.QApplication.translate("MainWindow", "Tab 1", None, QtGui.QApplication.UnicodeUTF8))
# ***
        self.groupBox.setTitle(QtGui.QApplication.translate("MainWindow", "Stargate", None, QtGui.QApplication.UnicodeUTF8))
        self.label_2.setText(QtGui.QApplication.translate("MainWindow", "Port:", None, QtGui.QApplication.UnicodeUTF8))
        self.label_3.setText(QtGui.QApplication.translate("MainWindow", "Server:", None, QtGui.QApplication.UnicodeUTF8))
        self.fileEdit_2.setText(QtGui.QApplication.translate("MainWindow", "???", None, QtGui.QApplication.UnicodeUTF8))
        self.groupBox_2.setTitle(QtGui.QApplication.translate("MainWindow", "Info", None, QtGui.QApplication.UnicodeUTF8))
        self.groupBox_4.setTitle(QtGui.QApplication.translate("MainWindow", "State", None, QtGui.QApplication.UnicodeUTF8))
        self.label_4.setText(QtGui.QApplication.translate("MainWindow", "Waiting...", None, QtGui.QApplication.UnicodeUTF8))
        self.label.setText(QtGui.QApplication.translate("MainWindow", "(C) 2007 Rafael Treviño Menéndez", None, QtGui.QApplication.UnicodeUTF8))

# ***
if __name__ == "__main__":
    app = QtGui.QApplication(sys.argv)
    MainWindow = QtGui.QMainWindow()
    ui = Ui_MainWindow()
    ui.setupUi(MainWindow)
    MainWindow.show()
    sys.exit(app.exec_())
