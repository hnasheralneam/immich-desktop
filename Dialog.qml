import QtQuick
import QtQuick.Dialogs


Item {
    Dialog {
        id: errorDialog
        objectName: errorDialog
        title: "Uhhh so we kinda ran into a problem"
        visible: false
        onAccepted: {
            visible = false
        }
    }
}
