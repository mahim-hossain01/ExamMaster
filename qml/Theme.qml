pragma Singleton
import QtQuick

// Central Design Tokens for MCQ Master
QtObject {
    // Core Surfaces
    readonly property color bgWindow: "#121212"
    readonly property color bgSidebar: "#121212"
    readonly property color bgPanel: "#1F1F1F"
    readonly property color bgCard: "#252525"
    readonly property color bgInput: "#181818"
    readonly property color bgHover: "#1A1A1A"
    readonly property color bgSelected: "#2A2A2A"
    readonly property color bgOverlay: "#B3000000"

    // Borders & Dividers
    readonly property color borderSubtle: "#2E2E2E"
    readonly property color borderFocus: "#3B82F6"

    // Text Colours
    readonly property color textPrimary: "#F2F2F2"
    readonly property color textSecondary: "#9A9A9A"
    readonly property color textOnAccent: "#FFFFFF"

    // Accent & Semantic Colours
    readonly property color accent: "#3B82F6"
    readonly property color accentHover: "#2563EB"
    readonly property color accentPressed: "#1D4ED8"
    readonly property color accentSoft: "#1E2A44"

    readonly property color success: "#22C55E"
    readonly property color successSoft: "#162B1E"
    readonly property color danger: "#EF4444"
    readonly property color dangerHover: "#DC2626"
    readonly property color dangerSoft: "#2C1616"
    readonly property color warning: "#F59E0B"

    // 8px Spacing Scale
    readonly property int spaceXS: 4
    readonly property int spaceSM: 8
    readonly property int spaceMD: 16
    readonly property int spaceLG: 24
    readonly property int spaceXL: 32

    // Radii
    readonly property int radiusCheckbox: 5
    readonly property int radiusSM: 8
    readonly property int radiusMD: 12
    readonly property int radiusLG: 16
    readonly property int radiusPanel: 20
    readonly property int radiusPill: 999

    // Typography
    readonly property string fontFamily: Qt.fontFamilies().indexOf("Inter") !== -1 ? "Inter" : "Segoe UI"
    readonly property int fontXS: 12
    readonly property int fontSM: 13
    readonly property int fontMD: 14
    readonly property int fontLG: 18
    readonly property int fontXL: 24
    readonly property int fontTitle: 28

    // Layout & Motion
    readonly property int sidebarWidth: 232
    readonly property int rowHeight: 64
    readonly property int transitionMs: 120
}
