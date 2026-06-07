#include "ActivateUserDialog.h"

#include <imgui.h>

#include "EngineInterface/SimulationFacade.h"
#include "Network/NetworkService.h"

#include "AlienImGui.h"
#include "GenericMessageDialog.h"
#include "BrowserWindow.h"
#include "CreateUserDialog.h"
#include "StyleRepository.h"

void ActivateUserDialog::initIntern(SimulationFacade simulationFacade)
{
    _simulationFacade = simulationFacade;
}

void ActivateUserDialog::open(std::string const& userName, std::string const& password, UserInfo const& userInfo)
{
    AlienDialog::open();
    _userName = userName;
    _password = password;
    _userInfo = userInfo;
}

ActivateUserDialog::ActivateUserDialog()
    : AlienDialog("激活用户")
{}

void ActivateUserDialog::processIntern()
{
    AlienImGui::Text("请输入发送到您邮箱地址的验证码。");
    AlienImGui::HelpMarker(
        "如果没有收到邮件，请检查您的垃圾邮件文件夹。如果在那里也没有收到邮件，请尝试使用另一个"
        "邮箱地址注册。如果仍然不行，请联系 info@alien-project.org。");
    AlienImGui::Separator();
    AlienImGui::InputText(AlienImGui::InputTextParameters().hint("验证码（区分大小写）").textWidth(0), _confirmationCode);

    AlienImGui::Separator();

    ImGui::BeginDisabled(_confirmationCode.empty());
    if (AlienImGui::Button("确定")) {
        close();
        onActivateUser();
    }
    ImGui::EndDisabled();
    ImGui::SetItemDefaultFocus();

    ImGui::SameLine();
    AlienImGui::VerticalSeparator();

    ImGui::SameLine();
    if (AlienImGui::Button("重新发送")) {
        CreateUserDialog::get().onCreateUser();
    }

    ImGui::SameLine();
    if (AlienImGui::Button("发送到其他邮箱地址")) {
        close();
        CreateUserDialog::get().open(_userName, _password, _userInfo);
    }

    ImGui::SameLine();
    AlienImGui::VerticalSeparator();

    ImGui::SameLine();
    if (AlienImGui::Button("取消")) {
        close();
    }
}

void ActivateUserDialog::onActivateUser()
{
    auto result = NetworkService::get().activateUser(_userName, _password, _userInfo, _confirmationCode);
    if (result) {
        LoginErrorCode errorCode;
        result |= NetworkService::get().login(errorCode, _userName, _password, _userInfo);
    }
    if (!result) {
        GenericMessageDialog::get().information("错误", "服务器发生错误。您输入的验证码可能不正确。\n请尝试重新注册。");
    } else {
        GenericMessageDialog::get().information(
            "信息",
            "用户 '" + _userName
                + "' 已成功创建。\n您已登录，现在可以上传您自己的模拟，\n或为他人的模拟点赞。");
        BrowserWindow::get().onRefresh();
    }
}
