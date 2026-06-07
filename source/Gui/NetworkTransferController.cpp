#include "NetworkTransferController.h"

#include "Base/VersionParserService.h"
#include "EngineInterface/SimulationFacade.h"
#include "PersisterInterface/TaskProcessor.h"

#include "GenericMessageDialog.h"
#include "TemporalControlWindow.h"
#include "Viewport.h"
#include "EditorController.h"
#include "GenomeEditorWindow.h"
#include "BrowserWindow.h"
#include "OverlayController.h"

void NetworkTransferController::init(SimulationFacade simulationFacade, PersisterFacade persisterFacade)
{
    _simulationFacade = simulationFacade;
    _persisterFacade = persisterFacade;
    _downloadProcessor = _TaskProcessor::createTaskProcessor(_persisterFacade);
    _uploadProcessor = _TaskProcessor::createTaskProcessor(_persisterFacade);
    _replaceProcessor = _TaskProcessor::createTaskProcessor(_persisterFacade);
    _deleteProcessor = _TaskProcessor::createTaskProcessor(_persisterFacade);
    _editProcessor = _TaskProcessor::createTaskProcessor(_persisterFacade);
    _moveProcessor = _TaskProcessor::createTaskProcessor(_persisterFacade);
}

void NetworkTransferController::onDownload(DownloadNetworkResourceRequestData const& requestData)
{
    printOverlayMessage("下载中 ...");

    _downloadProcessor->executeTask(
        [&](auto const& senderId) {
            return _persisterFacade->scheduleDownloadNetworkResource(
                SenderInfo{.senderId = senderId, .wishResultData = true, .wishErrorInfo = true}, requestData);
        },
        [&](auto const& requestId) {
            auto data = _persisterFacade->fetchDownloadNetworkResourcesData(requestId);

            if (data.resourceType == NetworkResourceType_Simulation) {
                _persisterFacade->shutdown();
                _simulationFacade->closeSimulation();
                std::optional<std::string> errorMessage;
                auto const& deserializedSimulation = std::get<DeserializedSimulation>(data.resourceData);
                try {
                    _simulationFacade->newSimulation(
                        deserializedSimulation.auxiliaryData.timestep,
                        deserializedSimulation.auxiliaryData.generalSettings,
                        deserializedSimulation.auxiliaryData.simulationParameters);
                    _simulationFacade->setRealTime(deserializedSimulation.auxiliaryData.realTime);
                    _simulationFacade->setClusteredSimulationData(deserializedSimulation.mainData);
                    _simulationFacade->setStatisticsHistory(deserializedSimulation.statistics);
                } catch (CudaMemoryAllocationException const& exception) {
                    errorMessage = exception.what();
                } catch (...) {
                    errorMessage = "加载模拟失败。";
                }
                if (errorMessage) {
                    showMessage("错误", *errorMessage);
                    _simulationFacade->closeSimulation();
                    _simulationFacade->newSimulation(
                        deserializedSimulation.auxiliaryData.timestep,
                        deserializedSimulation.auxiliaryData.generalSettings,
                        deserializedSimulation.auxiliaryData.simulationParameters);
                }
                _persisterFacade->restart();

                Viewport::get().setCenterInWorldPos(deserializedSimulation.auxiliaryData.center);
                Viewport::get().setZoomFactor(deserializedSimulation.auxiliaryData.zoom);
                TemporalControlWindow::get().onSnapshot();

                printOverlayMessage(data.resourceName);
            } else {
                EditorController::get().setOn(true);
                GenomeEditorWindow::get().openTab(std::get<GenomeDescription>(data.resourceData));
            }
            if (VersionParserService::get().isVersionNewer(data.resourceVersion)) {
                std::string dataTypeString = data.resourceType == NetworkResourceType_Simulation ? "模拟" : "基因组";
                GenericMessageDialog::get().information(
                    "警告",
                    "下载成功，但该" + dataTypeString
                        + "是使用更新版本的 ALIEN\n"
                          "生成的。因此，该"
                        + dataTypeString
                        + "可能无法按预期工作。\n"
                          "请访问\n\nhttps://github.com/chrxh/alien\n\n获取最新版本。");
            }
        },
        [](auto const& errors) { GenericMessageDialog::get().information("错误", errors); });
}

void NetworkTransferController::onUpload(UploadNetworkResourceRequestData const& requestData)
{
    printOverlayMessage("上传中 ...");

    _uploadProcessor->executeTask(
        [&](auto const& senderId) {
            return _persisterFacade->scheduleUploadNetworkResource(
                SenderInfo{.senderId = senderId, .wishResultData = true, .wishErrorInfo = true}, requestData);
        },
        [&](auto const& requestId) {
            _persisterFacade->fetchUploadNetworkResourcesData(requestId);
            BrowserWindow::get().onRefresh();
        },
        [](auto const& errors) { GenericMessageDialog::get().information("错误", errors); });
}

void NetworkTransferController::onReplace(ReplaceNetworkResourceRequestData const& requestData)
{
    printOverlayMessage("替换中 ...");

    _replaceProcessor->executeTask(
        [&](auto const& senderId) {
            return _persisterFacade->scheduleReplaceNetworkResource(
                SenderInfo{.senderId = senderId, .wishResultData = true, .wishErrorInfo = true}, requestData);
        },
        [&](auto const& requestId) {
            _persisterFacade->fetchReplaceNetworkResourcesData(requestId);
            BrowserWindow::get().onRefresh();
        },
        [](auto const& errors) { GenericMessageDialog::get().information("错误", errors); });
}

void NetworkTransferController::onDelete(DeleteNetworkResourceRequestData const& requestData)
{
    printOverlayMessage("删除中 ...");

    _deleteProcessor->executeTask(
        [&](auto const& senderId) {
            return _persisterFacade->scheduleDeleteNetworkResource(
                SenderInfo{.senderId = senderId, .wishResultData = true, .wishErrorInfo = true}, requestData);
        },
        [&](auto const& requestId) {
            _persisterFacade->fetchDeleteNetworkResourcesData(requestId);
            BrowserWindow::get().onRefresh();
        },
        [](auto const& errors) { GenericMessageDialog::get().information("错误", errors); });
}

void NetworkTransferController::onEdit(EditNetworkResourceRequestData const& requestData)
{
    printOverlayMessage("正在应用更改 ...");

    _editProcessor->executeTask(
        [&](auto const& senderId) {
            return _persisterFacade->scheduleEditNetworkResource(
                SenderInfo{.senderId = senderId, .wishResultData = true, .wishErrorInfo = true}, requestData);
        },
        [&](auto const& requestId) {
            _persisterFacade->fetchEditNetworkResourcesData(requestId);
            BrowserWindow::get().onRefresh();
        },
        [](auto const& errors) { GenericMessageDialog::get().information("错误", errors); });
}

void NetworkTransferController::onMove(MoveNetworkResourceRequestData const& requestData)
{
    printOverlayMessage("正在更改可见性 ...");

    _moveProcessor->executeTask(
        [&](auto const& senderId) {
            return _persisterFacade->scheduleMoveNetworkResource(SenderInfo{.senderId = senderId, .wishResultData = true, .wishErrorInfo = true}, requestData);
        },
        [&](auto const& requestId) {
            _persisterFacade->fetchMoveNetworkResourcesData(requestId);
            BrowserWindow::get().onRefresh();
        },
        [](auto const& errors) { GenericMessageDialog::get().information("错误", errors); });
}

void NetworkTransferController::process()
{
    _downloadProcessor->process();
    _uploadProcessor->process();
    _replaceProcessor->process();
    _deleteProcessor->process();
    _editProcessor->process();
    _moveProcessor->process();
}
