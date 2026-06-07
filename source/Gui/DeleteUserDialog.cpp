#include "DeleteUserDialog.h"

#include <imgui.h>

#include "Network/NetworkService.h"

#include "AlienImGui.h"
#include "BrowserWindow.h"
#include "CreateUserDialog.h"
#include "GenericMessageDialog.h"

DeleteUserDialog::DeleteUserDialog()
    : AlienDialog("删除用户")
{}

void DeleteUserDialog::processIntern()
{
    AlienImGui::Text(
        "警告：用户 '" + *NetworkService::get().getLoggedInUserName()
        + "' 的所有数据都将在服务器端被删除。\n这些数据包括点赞、模拟和账户数据。");
    AlienImGui::Separator();

    AlienImGui::InputText(AlienImGui::InputTextParameters().hint("重新输入密码").password(true).textWidth(0), _reenteredPassword);
    AlienImGui::Separator();

    ImGui::BeginDisabled(_reenteredPassword.empty());
    if (AlienImGui::Button("删除")) {
        close();
        if (_reenteredPassword == *NetworkService::get().getPassword()) {
            onDelete();
        } else {
            GenericMessageDialog::get().information("错误", "密码不匹配。");
        }
        _reenteredPassword.clear();
    }
    ImGui::EndDisabled();
    ImGui::SetItemDefaultFocus();

    ImGui::SameLine();
    if (AlienImGui::Button("取消")) {
        close();
        _reenteredPassword.clear();
    }
}

void DeleteUserDialog::onDelete()
{
    auto userName = *NetworkService::get().getLoggedInUserName();
    if (NetworkService::get().deleteUser()) {
        BrowserWindow::get().onRefresh();
        GenericMessageDialog::get().information("信息", "用户 '" + userName + "' 已被删除。\n您已登出。");
    } else {
        GenericMessageDialog::get().information("错误", "服务器发生错误。");
    }
}
