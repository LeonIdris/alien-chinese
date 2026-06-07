#include "CreateUserDialog.h"

#include <imgui.h>
#include <Fonts/IconsFontAwesome5.h>

#include "Network/NetworkService.h"

#include "AlienImGui.h"
#include "GenericMessageDialog.h"
#include "ActivateUserDialog.h"

CreateUserDialog::CreateUserDialog()
    : AlienDialog("创建用户")
{}

void CreateUserDialog::open(std::string const& userName, std::string const& password, UserInfo const& userInfo)
{
    AlienDialog::open();
    _userName = userName;
    _password = password;
    _email.clear();
    _userInfo = userInfo;
}

void CreateUserDialog::processIntern()
{
    AlienImGui::Text("安全信息");
    AlienImGui::HelpMarker("与服务器之间的数据传输通过 https 加密。在服务器端，邮箱地址不以明文存储，而是"
                           "以 SHA-256 哈希值的形式保存在数据库中。");
    AlienImGui::Text("数据隐私政策");
    AlienImGui::HelpMarker("您输入的邮箱地址不会被转交给第三方，仅用于以下两个目的：1) 发送"
                           "验证码。"
                           "2) 邮箱地址的 SHA-256 哈希值会存储在服务器上，用于验证该邮箱是否尚未被使用。");
    AlienImGui::Separator();
    AlienImGui::Text("请输入您的邮箱地址，以接收\n新用户的验证码。");
    AlienImGui::Separator();
    AlienImGui::InputText(AlienImGui::InputTextParameters().hint("邮箱").textWidth(0), _email);

    AlienImGui::Separator();

    ImGui::BeginDisabled(_email.empty());
    if (AlienImGui::Button("创建用户")) {
        close();

        onCreateUser();
    }
    ImGui::EndDisabled();
    ImGui::SetItemDefaultFocus();

    ImGui::SameLine();
    if (AlienImGui::Button("取消")) {
        close();
    }
}

void CreateUserDialog::onCreateUser()
{
    if (NetworkService::get().createUser(_userName, _password, _email)) {
        ActivateUserDialog::get().open(_userName, _password, _userInfo);
    } else {
        GenericMessageDialog::get().information(
            "错误",
            "服务器发生错误。这可能与以下原因有关：\n" ICON_FA_CARET_RIGHT
            " 您的用户名或邮箱地址已被使用，\n" ICON_FA_CARET_RIGHT " 或者您的用户"
            "名中包含空格。");
    }
}
