import QtQuick

Item {
    id: root
    width: 1200
    height: 660
    clip: true

    signal appRequested(string appId)

    readonly property string appFontFamily: fontLoader.name
    readonly property string appFontStyleName: "Bold Condensed"

    Item {
        id: panelRoot
        anchors.fill: parent

        Background {
            width: parent.width; height: parent.height; anchors.right: parent.right
        }

        FontLoader {
            id: fontLoader
            source: "qrc:/images/Roboto-BoldCondensed.ttf"
        }

        Rectangle {
            anchors.fill: parent
            radius: 10
            color: "#3f101820"
            border.width: 1
            border.color: "#80ffffff"
        }

        Text {
            x: 30
            y: 24
            text: "Thư viện ứng dụng"
            color: "white"
            font.family: root.appFontFamily
            font.styleName: root.appFontStyleName
            font.pixelSize: 30
        }

        ListModel {
            id: applicationModel

            ListElement { appId: "homescreen"; label: "Màn hình chính"; icon: "images/home.png" }
            ListElement { appId: "mediaplayer"; label: "Âm nhạc"; icon: "images/music.png" }
            ListElement { appId: "navigation"; label: "Dẫn đường"; icon: "images/map.png" }
            ListElement { appId: "phone"; label: "Điện thoại"; icon: "images/phone.png" }
            ListElement { appId: "settings"; label: "Cài đặt"; icon: "images/settings.png" }
            ListElement { appId: "social"; label: "Youtube"; icon: "images/youtube.png" }
            ListElement { appId: "hvac"; label: "Điều hòa"; icon: "images/settings.png" }
            ListElement { appId: "androidauto"; label: "Android Auto"; icon: "" }
        }

        GridView {
            id: appGrid
            x: 24
            y: 80
            width: parent.width - 48
            height: parent.height - 100
            model: applicationModel
            cellWidth: width / 5
            cellHeight: 250
            clip: true
            boundsBehavior: Flickable.StopAtBounds

            delegate: Item {
                width: appGrid.cellWidth
                height: appGrid.cellHeight

                Rectangle {
                    anchors.fill: parent
                    anchors.margins: 12
                    radius: 18
                    color: appMouse.pressed ? "#80406fa8" : "#48152232"
                    border.width: 1
                    border.color: appMouse.containsMouse ? "#b3ffffff" : "#50ffffff"

                    Image {
                        anchors.horizontalCenter: parent.horizontalCenter
                        y: 30
                        width: 86
                        height: 86
                        source: model.icon
                        visible: model.appId !== "androidauto"
                        fillMode: Image.PreserveAspectFit
                        smooth: true
                    }

                    Rectangle {
                        anchors.horizontalCenter: parent.horizontalCenter
                        y: 30
                        width: 86
                        height: 86
                        radius: 24
                        visible: model.appId === "androidauto"
                        color: "#ffffff"
                        border.width: 2
                        border.color: "#46d7ff"

                        Rectangle {
                            anchors.fill: parent
                            anchors.margins: 6
                            radius: 20
                            color: "#101820"
                            border.width: 1
                            border.color: "#80ffffff"
                        }

                        Text {
                            anchors.centerIn: parent
                            text: "AA"
                            color: "#46d7ff"
                            font.family: root.appFontFamily
                            font.styleName: root.appFontStyleName
                            font.pixelSize: 34
                        }
                    }

                    Text {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: 28
                        text: model.label
                        color: "white"
                        font.family: root.appFontFamily
                        font.styleName: root.appFontStyleName
                        font.pixelSize: 21
                        horizontalAlignment: Text.AlignHCenter
                        elide: Text.ElideRight
                    }

                    MouseArea {
                        id: appMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        onClicked: root.appRequested(model.appId)
                    }
                }
            }
        }
    }
}
