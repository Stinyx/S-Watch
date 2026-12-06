
#pragma once

#include "hardware/Display.h"
#include "services/SettingsManager.h"
#include "Screen.h"
#include <vector>

class Selection {
public:
    Selection(const char* name, void (*callback)()) : name(name), callback(callback) {}

    void (*callback)();
    const char* name;
};

class Menu : public Screen {
public:
    void newSelection(const char* name, void (*callback)() = nullptr) {
        selections.emplace_back(name, callback);
    }

    void setSelected(int index) {
        if (index >= 0 && index < selections.size()) {
            selected = index;
        }
    }   

    void clearSelections() {
        selections.clear();
        selected = 0;
    }

    virtual bool showsSettingValues() const {
        return false;
    }

    void moveUp() {
        if (selections.empty()) return;
        selected = (selected + selections.size() - 1) % selections.size();
    }

    void moveDown() {
        if (selections.empty()) return;
        selected = (selected + 1) % selections.size();
    }

    void reset() {
        selected = 0;
    }

    void activate() {
        if (selections.empty()) return;
        if (selections[selected].callback) {
            selections[selected].callback();
        }
    }

    int size() {
        return selections.size();
    }

    int getSelected() {
        return selected;
    }

    const Selection& getSelection(size_t index) const {
        return selections[index];
    }

    void drawMenuItems() {
        const int visibleItems = 5;
        const int lineHeight = 24;
        const int startY = 70;

        const int totalItems = size();
        const int selectedIndex = getSelected();

        if (totalItems == 0) return;

        int menuScrollOffset = 0;

        if (selectedIndex >= visibleItems) {
            menuScrollOffset = selectedIndex - visibleItems + 1;
        }

        bool showTopArrow = menuScrollOffset > 0;
        bool showBottomArrow = menuScrollOffset + visibleItems < totalItems;

        if (showTopArrow) {
            display.setCursor(94, 53);
            display.print("^");
        }

        for (int row = 0; row < visibleItems; row++) {
            int selectionIndex = menuScrollOffset + row;

            if (selectionIndex >= totalItems) break;

            int y = startY + row * lineHeight;
            const Selection& selection = getSelection(selectionIndex);

            display.setCursor(18, y);
            display.print(selectionIndex == selectedIndex ? "> " : "  ");
            display.print(selection.name);

            if (showsSettingValues() && selectionIndex < settingsManager.settings.size()) {
                const Setting& setting =
                    settingsManager.settings[selectionIndex];

                display.setCursor(140, y);

                /* 
                if (setting.type == SettingType::Bool) {
                    display.print(setting.boolValue ? "ON" : "OFF");
                } else if (setting.choiceCount > 0) {
                    display.print(setting.choices[setting.choiceValue]);
                }
                */
            }
        }

        if (showBottomArrow) {
            display.setCursor(94, 190);
            display.print("v");
        }
    }

private:
    int selected = 0;
    std::vector<Selection> selections;
};
