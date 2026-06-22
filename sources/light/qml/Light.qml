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
        color: "#3f6f6f6f"
        radius: 10
        clip: true

        Background {
            width_: 1280
            height: 800
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
        }

        FontLoader {
            id: fontLoader
            source: "images/Roboto-BoldCondensed.ttf"
        }

        BorderColor {}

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
                borderWidth: 1
                c1: "white"
                c2: "white"
            }
        }

        Image {
            anchors.fill: parent
            source: "images/mercedes_light.png"
        }

        Text {
            id: titleText
            x: 30
            y: 30
            font.family: root.appFontFamily
            font.styleName: root.appFontStyleName
            font.pixelSize: 30
            color: "white"
            text: "Điều khiển đèn"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        MultiEffect {
            anchors.fill: titleText
            source: titleText
            shadowEnabled: true
            shadowColor: "black"
            shadowOpacity: 1.0
            shadowBlur: 0.5
            shadowHorizontalOffset: 5
            shadowVerticalOffset: 5
        }

        Rectangle {
            x: 30
            y: 100
            width: 400
            height: 100
            color: "#3f6f6f6f"
            radius: 20

            BorderColor {
                radius: 20
            }

            Rectangle {
                anchors.fill: parent
                scale: 1.01
                radius: 20
                color: "transparent"
                border.width: 3
                border.color: "transparent"

                layer.enabled: true
                layer.effect: MultiEffect {
                    blurEnabled: true
                    blur: 0.6
                }

                BorderColor {
                    borderWidth: 2
                    radius: 20
                }
            }
        }

        Rectangle {
            x: 30
            y: 240
            width: 100
            height: 100
            color: "#3f6f6f6f"
            radius: 20

            BorderColor {
                radius: 20
            }

            Rectangle {
                anchors.fill: parent
                scale: 1.01
                radius: 20
                color: "transparent"
                border.width: 3
                border.color: "transparent"

                layer.enabled: true
                layer.effect: MultiEffect {
                    blurEnabled: true
                    blur: 0.6
                }

                BorderColor {
                    borderWidth: 2
                    radius: 20
                }
            }
        }

        Rectangle {
            x: 180
            y: 240
            width: 100
            height: 100
            color: "#3f6f6f6f"
            radius: 20

            BorderColor {
                radius: 20
            }

            Rectangle {
                anchors.fill: parent
                scale: 1.01
                radius: 20
                color: "transparent"
                border.width: 3
                border.color: "transparent"

                layer.enabled: true
                layer.effect: MultiEffect {
                    blurEnabled: true
                    blur: 0.6
                }

                BorderColor {
                    borderWidth: 2
                    radius: 20
                }
            }
        }

        Rectangle {
            id: rect_
            visible: auto_light.checked || headlight.checked || taillight.checked || light_off.checked
            width: 100
            height: 98
            radius: 20

            Canvas {
                anchors.fill: parent
                antialiasing: true

                onPaint: {
                    const ctx = getContext("2d");
                    ctx.reset();

                    const r = 20;
                    const g = ctx.createLinearGradient(0, 0, width, 0);
                    g.addColorStop(0.3, "black");
                    g.addColorStop(1.0, "#fa001b53");

                    const x = 0, y = 0, w = width, h = height;
                    const rr = Math.max(0, Math.min(r, Math.min(w, h) / 2));

                    ctx.beginPath();
                    ctx.moveTo(x + rr, y);
                    ctx.lineTo(x + w - rr, y);
                    ctx.quadraticCurveTo(x + w, y, x + w, y + rr);
                    ctx.lineTo(x + w, y + h - rr);
                    ctx.quadraticCurveTo(x + w, y + h, x + w - rr, y + h);
                    ctx.lineTo(x + rr, y + h);
                    ctx.quadraticCurveTo(x, y + h, x, y + h - rr);
                    ctx.lineTo(x, y + rr);
                    ctx.quadraticCurveTo(x, y, x + rr, y);
                    ctx.closePath();

                    ctx.fillStyle = g;
                    ctx.fill();
                }
            }

            layer.enabled: true
            layer.effect: MultiEffect {
                shadowEnabled: true
                shadowColor: "#80FFFFFF"
                shadowOpacity: 1.0
                shadowBlur: 0.8
                shadowHorizontalOffset: 0
                shadowVerticalOffset: 0
            }
        }

        Rectangle {
            id: rect_fog_l
            visible: fog_l.checked
            width: 100
            height: 98
            radius: 20

            Canvas {
                anchors.fill: parent
                antialiasing: true

                onPaint: {
                    const ctx = getContext("2d");
                    ctx.reset();

                    const r = 20;
                    const g = ctx.createLinearGradient(0, 0, width, 0);
                    g.addColorStop(0.3, "black");
                    g.addColorStop(1.0, "#fa001b53");

                    const x = 0, y = 0, w = width, h = height;
                    const rr = Math.max(0, Math.min(r, Math.min(w, h) / 2));

                    ctx.beginPath();
                    ctx.moveTo(x + rr, y);
                    ctx.lineTo(x + w - rr, y);
                    ctx.quadraticCurveTo(x + w, y, x + w, y + rr);
                    ctx.lineTo(x + w, y + h - rr);
                    ctx.quadraticCurveTo(x + w, y + h, x + w - rr, y + h);
                    ctx.lineTo(x + rr, y + h);
                    ctx.quadraticCurveTo(x, y + h, x, y + h - rr);
                    ctx.lineTo(x, y + rr);
                    ctx.quadraticCurveTo(x, y, x + rr, y);
                    ctx.closePath();

                    ctx.fillStyle = g;
                    ctx.fill();
                }
            }

            layer.enabled: true
            layer.effect: MultiEffect {
                shadowEnabled: true
                shadowColor: "#80FFFFFF"
                shadowOpacity: 1.0
                shadowBlur: 0.8
                shadowHorizontalOffset: 0
                shadowVerticalOffset: 0
            }
        }

        Rectangle {
            id: rect_fog_r
            visible: fog_r.checked
            width: 100
            height: 98
            radius: 20

            Canvas {
                anchors.fill: parent
                antialiasing: true

                onPaint: {
                    const ctx = getContext("2d");
                    ctx.reset();

                    const r = 20;
                    const g = ctx.createLinearGradient(0, 0, width, 0);
                    g.addColorStop(0.3, "black");
                    g.addColorStop(1.0, "#fa001b53");

                    const x = 0, y = 0, w = width, h = height;
                    const rr = Math.max(0, Math.min(r, Math.min(w, h) / 2));

                    ctx.beginPath();
                    ctx.moveTo(x + rr, y);
                    ctx.lineTo(x + w - rr, y);
                    ctx.quadraticCurveTo(x + w, y, x + w, y + rr);
                    ctx.lineTo(x + w, y + h - rr);
                    ctx.quadraticCurveTo(x + w, y + h, x + w - rr, y + h);
                    ctx.lineTo(x + rr, y + h);
                    ctx.quadraticCurveTo(x, y + h, x, y + h - rr);
                    ctx.lineTo(x, y + rr);
                    ctx.quadraticCurveTo(x, y, x + rr, y);
                    ctx.closePath();

                    ctx.fillStyle = g;
                    ctx.fill();
                }
            }

            layer.enabled: true
            layer.effect: MultiEffect {
                shadowEnabled: true
                shadowColor: "#80FFFFFF"
                shadowOpacity: 1.0
                shadowBlur: 0.8
                shadowHorizontalOffset: 0
                shadowVerticalOffset: 0
            }
        }

        Row {
            x: 30
            y: 100
            width: 400
            height: 100
            spacing: 0

            ButtonControl {
                id: auto_light
                width: 100
                height: 100
                source: "images/light_auto.png"
                width_image: 50
                height_image: 50

                onClicked: {
                    rect_.x = 30
                    rect_.y = 100
                    headlight.checked = true
                    taillight.checked = true
                    light_off.checked = true
                }
            }

            ButtonControl {
                id: headlight
                width: 100
                height: 100
                source: "images/headlight.png"
                width_image: 50
                height_image: 50

                onClicked: {
                    rect_.x = 130
                    rect_.y = 100
                    auto_light.checked = true
                    taillight.checked = true
                    light_off.checked = true
                }
            }

            ButtonControl {
                id: taillight
                width: 100
                height: 100
                source: "images/taillight.png"
                width_image: 50
                height_image: 50

                onClicked: {
                    rect_.x = 230
                    rect_.y = 100
                    headlight.checked = true
                    auto_light.checked = true
                    light_off.checked = true
                }
            }

            ButtonControl {
                id: light_off
                width: 100
                height: 100
                source: "images/light_off.png"
                width_image: 50
                height_image: 50

                onClicked: {
                    rect_.x = 330
                    rect_.y = 100
                    headlight.checked = true
                    taillight.checked = true
                    auto_light.checked = true
                }
            }
        }

        ButtonControl {
            id: fog_l
            x: 30
            y: 240
            width: 100
            height: 100
            source: "images/fog_light_l.png"
            width_image: 50
            height_image: 50

            onClicked: {
                rect_fog_l.x = 30
                rect_fog_l.y = 240
            }
        }

        ButtonControl {
            id: fog_r
            x: 180
            y: 240
            width: 100
            height: 100
            source: "images/fog_light_r.png"
            width_image: 50
            height_image: 50

            onClicked: {
                rect_fog_r.x = 180
                rect_fog_r.y = 240
            }
        }

        ButtonControl {
            id: settings
            x: 30
            y: 550
            width: 80
            height: 80
            source: "images/settings.png"
            width_image: 30
            height_image: 30
        }
    }
}