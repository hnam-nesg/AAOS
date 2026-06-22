import QtQuick
import QtQuick.Controls
import QtQuick.Effects


Item {
    id: root

    width: 860
    height: 660
    clip: true

    readonly property string appFontFamily: typeof AppFontFamily === "string" && AppFontFamily.length > 0 ? AppFontFamily : fontLoader.name
    readonly property string appFontStyleName: typeof AppFontStyleName === "string" && AppFontStyleName.length > 0 ? AppFontStyleName : "Bold Condensed"

    Rectangle {
        id: panel

        anchors.fill: parent
        radius: 10
        color: "#3f6f6f6f"
        clip: true

        Background {
            width: parent.width
            height: parent.height
            anchors.right: parent.right
        }

        Image {
            x: 370
            y: 30
            width: 600
            height: 600
            source: "images/background.png"
            fillMode: Image.PreserveAspectFit
            smooth: true
        }

        FontLoader {
            id: fontLoader
            source: "qrc:/images/Roboto-BoldCondensed.ttf"
        }

        BorderColor {
            anchors.fill: parent
            radius: 10
            borderWidth: 1
        }

        Rectangle {
            anchors.fill: parent
            radius: 10
            color: "transparent"
            border.width: 3
            border.color: "transparent"

            layer.enabled: true
            layer.effect: MultiEffect {
                blurEnabled: true
                blur: 0.6
            }

            BorderColor {
                anchors.fill: parent
                borderWidth: 1
                radius: 10
                c1: "white"
                c2: "white"
            }
        }

        Text {
            x: 30
            y: 30
            text: "Gương chiếu hậu"
            color: "white"
            font.family: root.appFontFamily
            font.styleName: root.appFontStyleName
            font.pixelSize: 30
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter

        }

        Rectangle {
            x: 30
            y: 100
            width: 300
            height: 120
            color: "#3f6f6f6f"
            radius: 20

            BorderColor {
                anchors.fill: parent
                radius: 20
            }

            Rectangle {
                anchors.fill: parent
                scale: 1.01
                radius: 20
                color: "transparent"
                border.width: 3
                border.color: "transparent"

                BorderColor {
                    anchors.fill: parent
                    borderWidth: 2
                    radius: 20
                }
            }
        }

        Rectangle {
            x: 30
            y: 240
            width: 300
            height: 60
            color: "#3f6f6f6f"
            radius: 15

            BorderColor {
                anchors.fill: parent
                radius: 15
            }

            Rectangle {
                anchors.fill: parent
                scale: 1.01
                radius: 15
                color: "transparent"
                border.width: 3
                border.color: "transparent"

                BorderColor {
                    anchors.fill: parent
                    borderWidth: 2
                    radius: 15
                }
            }
        }

        HL_Button {
            id: rect_
            width: 150
            height: 120
            radius: 20
            visible: mirror_l.checked || mirror_r.checked
        }

        HL_Button {
            id: rect_mirror
            width: 300
            height: 60
            radius: 15
            visible: mirror_g.checked
        }

        Row {
            x: 30
            y: 100
            width: 300
            height: 120
            spacing: 0

            ButtonControl {
                id: mirror_l
                width: 150
                height: 120
                source: "images/mirror-left.png"
                width_image: 60
                height_image: 60

                onClicked: {
                    rect_.x = 30
                    rect_.y = 100
                    mirror_r.checked = true
                }
            }

            ButtonControl {
                id: mirror_r
                width: 150
                height: 120
                source: "images/mirror-right.png"
                width_image: 60
                height_image: 60

                onClicked: {
                    rect_.x = 180
                    rect_.y = 100
                    mirror_l.checked = true
                }
            }
        }

        ButtonControl {
            id: mirror_g
            x: 30
            y: 240
            width: 300
            height: 60
            activeText: true
            contentText: "Gập gương"

            onClicked: {
                rect_mirror.x = 30
                rect_mirror.y = 240
            }
        }

        Image {
            x: 30
            y: 340
            width: 300
            height: 2
            source: "images/line_devider.png"
        }

        Text {
            x: 30
            y: 370
            text: "Tự động gập khi khóa xe"
            color: "white"
            font.family: root.appFontFamily
            font.styleName: root.appFontStyleName
            font.pixelSize: 25
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        Rectangle {
            x: 30
            y: 410
            width: 200
            height: 60
            color: "#3f6f6f6f"
            radius: 15

            BorderColor {
                anchors.fill: parent
                radius: 15
            }

            Rectangle {
                anchors.fill: parent
                scale: 1.01
                radius: 15
                color: "transparent"
                border.width: 3
                border.color: "transparent"

                BorderColor {
                    anchors.fill: parent
                    borderWidth: 2
                    radius: 15
                }
            }
        }

        HL_Button {
            id: auto_mirror
            width: 100
            height: 60
            radius: 15
            visible: auto_mirror_off.checked || auto_mirror_on.checked
        }

        Row {
            x: 30
            y: 410
            width: 200
            height: 60
            spacing: 0

            ButtonControl {
                id: auto_mirror_off
                width: 100
                height: 60
                activeText: true
                contentText: "Tắt"

                onClicked: {
                    auto_mirror.x = 30
                    auto_mirror.y = 410
                    auto_mirror_on.checked = true
                }
            }

            ButtonControl {
                id: auto_mirror_on
                width: 100
                height: 60
                activeText: true
                contentText: "Bật"

                onClicked: {
                    auto_mirror.x = 130
                    auto_mirror.y = 410
                    auto_mirror_off.checked = true
                }
            }
        }

        Text {
            x: 30
            y: 510
            text: "Tự động nghiêng khi lùi"
            color: "white"
            font.family: root.appFontFamily
            font.styleName: root.appFontStyleName
            font.pixelSize: 25
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        Rectangle {
            x: 30
            y: 550
            width: 400
            height: 60
            color: "#3f6f6f6f"
            radius: 15

            BorderColor {
                anchors.fill: parent
                radius: 15
            }

            Rectangle {
                anchors.fill: parent
                scale: 1.01
                radius: 15
                color: "transparent"
                border.width: 3
                border.color: "transparent"

                BorderColor {
                    anchors.fill: parent
                    borderWidth: 2
                    radius: 15
                }
            }
        }

        HL_Button {
            id: auto_mirror_2
            width: 100
            height: 60
            radius: 15
            visible: off.checked || left.checked || right.checked || on.checked
        }

        Row {
            x: 30
            y: 550
            width: 400
            height: 60
            spacing: 0

            ButtonControl {
                id: off
                width: 100
                height: 60
                activeText: true
                contentText: "Tắt"

                onClicked: {
                    auto_mirror_2.x = 30
                    auto_mirror_2.y = 550
                    left.checked = true
                    right.checked = true
                    on.checked = true
                }
            }

            ButtonControl {
                id: left
                width: 100
                height: 60
                activeText: true
                contentText: "Trái"

                onClicked: {
                    auto_mirror_2.x = 130
                    auto_mirror_2.y = 550
                    off.checked = true
                    right.checked = true
                    on.checked = true
                }
            }

            ButtonControl {
                id: right
                width: 100
                height: 60
                activeText: true
                contentText: "Phải"

                onClicked: {
                    auto_mirror_2.x = 230
                    auto_mirror_2.y = 550
                    left.checked = true
                    off.checked = true
                    on.checked = true
                }
            }

            ButtonControl {
                id: on
                width: 100
                height: 60
                activeText: true
                contentText: "Cả hai"

                onClicked: {
                    auto_mirror_2.x = 330
                    auto_mirror_2.y = 550
                    left.checked = true
                    right.checked = true
                    off.checked = true
                }
            }
        }
    }
}
