import QtQuick
import QtQuick.Window
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    width: 800
    height: 600
    visible: true
    title: qsTr("Lua and Qt Experiment")

    menuBar: MenuBar {
        Menu {
            title: "&File"
            Action {
                text: "&Quit"
                onTriggered: Qt.quit()
            }
        }
    }

    QtObject {
        id: testingThing
        objectName: "testing"

        property string name: "huuhaa"
        property int x: 100
        property int y: 100

        function dump() {
            console.debug(name,x,y)
        }

        function hello(xx : int) : int {
            console.debug("Hello testing", xx)
            return 123456;
        }

        function getInt() : int {
            console.debug("HelloInt")
            return 123456;
        }

        function getString() : string {
            return "bloop"
        }

        function getNothing() : void {
            console.debug("plops")
        }
    }

    QtObject {
        objectName: "dummy"
        property point p: Qt.point(-230, 2250);
        property vector2d v2: Qt.vector2d(312, 452);
        property vector3d v3: Qt.vector3d(12, 52, 43);
        property int i: 1;

        onIChanged: console.debug("I is now", i)

        function aa(a,b,c : int) : void {
            console.debug("plops", a, b, c)
        }

        function boat(a : int ,b : double,c : int) : int {
            console.debug("plops", a, b, c)
            return a+b+c
        }

        function setIndex(si : int) : int {
            i=si;
            return i;
        }

        function bb() : string {
            console.debug("plops")
            return "whatever"
        }

        function hello(a : int,b : int,c : int) : int {
            console.debug("Hello dummy abc", a+b+c)
            return a+b+c;
        }

        function plaa(a : int,b : int,c : string) : int {
            console.debug("Hello ploop", a+b+c)
            return a+b
        }

        function pla(a,b,c) : int {
            console.debug("Hello ploop", a+b+c)
            return "plopsispopsis"
        }

        function ploop(a : double,b : double,c : double) : string {
            console.debug("Hello ploop", a+b+c)
            return "plopsispopsis"
        }

    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 8
        spacing: 8
        Label {
            text: "Script"
        }

        TextArea {
            id: scriptText
            Layout.minimumHeight: 80
            Layout.fillHeight: true
            Layout.fillWidth: true
        }

        Rectangle {
            id: r
            objectName: "rect"
            color: "red"
            height: 100
            Layout.fillWidth: true

            Rectangle {
                id: b
                color: "blue"
                objectName: "pallo"
                x: 10
                y: 10
                width: 8
                height: 8
                radius: 4
            }

        }

        Label {
            text: "Setup Script"
        }

        TextArea {
            id: scriptSetupText
            Layout.minimumHeight: 80
            Layout.fillHeight: true
            Layout.fillWidth: true
        }        
    }

    header: ToolBar {
        RowLayout {
            ToolButton {
                text: "Run"
                onClicked: {
                    lua.runScript(scriptText.text);
                }
            }
            ToolButton {
                text: "Setup"
                onClicked: {
                    lua.setScript(scriptSetupText.text);
                }
            }
            ToolButton {
                text: "Func"
                onClicked: {
                    lua.callFunction("helloLua");
                }
            }
            ToolButton {
                text: "Coroutine"
                onClicked: {
                    lua.invokeCoroutine("myloopy");
                }
            }
        }
    }
}
