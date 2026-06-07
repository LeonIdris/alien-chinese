#include "ResetPasswordDialog.h"

#include <imgui.h>

#include "AlienImGui.h"
#include "GenericMessageDialog.h"
#include "NewPasswordDialog.h"

ResetPasswordDialog::ResetPasswordDialog()
    : AlienDialog("重置密码")
{}

void ResetPasswordDialog::open(std::string const& userName, UserInfo const& userInfo)
{
    AlienDialog::open();
    _userName = userName;
    _email.clear();
    _userInfo = userInfo;
}

void ResetPasswordDialog::processIntern()
{
    AlienImGui::Text("安全信息");
    AlienImGui::HelpMarker("与服务器之间的数据传输通过 https 加密。在服务器端，邮箱地址不以明文存储，而是"
                           "以 SHA-256 哈希值的形式保存在数据库中。");
    AlienImGui::Text("数据隐私政策");
    AlienImGui::HelpMarker(
        "您输入的邮箱地址不会被转交给第三方，仅用于以下两个目的：1) 发送验证码。"
        "2) 邮箱地址的 SHA-256 哈希值会存储在服务器上，用于验证该邮箱是否尚未被使用。");
    AlienImGui::Separator();
    AlienImGui::Text("请输入您的邮箱地址，以接收\n用于重置密码的验证码。");
    AlienImGui::Separator();
    AlienImGui::InputText(AlienImGui::InputTextParameters().hint("邮箱").textWidth(0), _email);

    AlienImGui::Separator();

    ImGui::BeginDisabled(_email.empty());
    if (AlienImGui::Button("确定")) {
        close();

        onResetPassword();
    }
    ImGui::EndDisabled();
    ImGui::SetItemDefaultFocus();

    ImGui::SameLine();
    if (AlienImGui::Button("取消")) {
        close();
    }
}

void ResetPasswordDialog::onResetPassword()
{
    if (NetworkService::get().resetPassword(_userName, _email)) {
        NewPasswordDialog::get().open(_userName, _userInfo);
    } else {
        GenericMessageDialog::get().information(
            "错误", "服务器发生错误。这可能与\n邮箱地址有误有关。");
    }
}
