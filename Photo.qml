import QtQuick
import QtQuick.Controls

ApplicationWindow {
    id: root

    width: displayImage.implicitWidth
    height: displayImage.implicitHeight

    maximumWidth: Screen.width
    maximumHeight: Screen.height

    property string url

    Image {
        id: displayImage
        anchors.fill: parent
        source: root.url
        fillMode: Image.PreserveAspectFit
        layer.enabled: true
        layer.smooth: true
        layer.mipmap: true
    }

    PinchHandler {
        target: displayImage
    }
}
