#include "SelectionWindow.h"

#include <imgui.h>

#include "Base/StringHelper.h"

#include "EditorController.h"
#include "StyleRepository.h"
#include "EditorModel.h"

SelectionWindow::SelectionWindow()
    : AlienWindow("选择", "windows.selection", true)
{}

void SelectionWindow::processIntern()
{
    auto selection = EditorModel::get().getSelectionShallowData();
    ImGui::Text("细胞");
    ImGui::PushFont(StyleRepository::get().getLargeFont());
    ImGui::PushStyleColor(ImGuiCol_Text, Const::TextDecentColor);
    ImGui::TextUnformatted(StringHelper::format(selection.numCells).c_str());
    ImGui::PopStyleColor();
    ImGui::PopFont();

    ImGui::Text("已连接细胞");
    ImGui::PushFont(StyleRepository::get().getLargeFont());
    ImGui::PushStyleColor(ImGuiCol_Text, Const::TextDecentColor);
    ImGui::TextUnformatted(StringHelper::format(selection.numClusterCells).c_str());
    ImGui::PopStyleColor();
    ImGui::PopFont();

    ImGui::Text("能量粒子");
    ImGui::PushFont(StyleRepository::get().getLargeFont());
    ImGui::PushStyleColor(ImGuiCol_Text, Const::TextDecentColor);
    ImGui::TextUnformatted(StringHelper::format(selection.numParticles).c_str());
    ImGui::PopStyleColor();
    ImGui::PopFont();
}

bool SelectionWindow::isShown()
{
    return _on && EditorController::get().isOn();
}
