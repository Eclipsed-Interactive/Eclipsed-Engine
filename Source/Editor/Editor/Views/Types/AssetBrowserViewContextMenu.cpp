#ifdef ECL_EDITOR
#include "AssetBrowserViewContextMenu.h"

#include <filesystem>
#include "ImGui/imgui.h"

#include "Core/PathManager.h"

#include <fstream>

#include "Editor/Game/GameLoader.h"
#include "Editor/Game/GameModuleManager.h"

#include "EclipsedEngine/Scenes/SceneManager.h"
#include "ECS/ComponentManager.h"

#include "Input/Input.h"

#include "Editor/Game/GameCompiler.h"

#include "cereal/cereal.hpp"
#include "cereal/archives/json.hpp"

#include <Core/MainSingleton.h>

#include <Windows.h>
#include <Shellapi.h>

namespace Eclipse::Editor
{
	AssetBrowserViewContextMenu::AssetBrowserViewContextMenu() : AbstractContextMenu("AssetsCtxMenu") {}



	const std::filesystem::path& AssetBrowserViewContextMenu::GetActivePath()
	{
		return activePath;
	}
	void AssetBrowserViewContextMenu::SetActivePath(const std::filesystem::path& aPath)
	{
		const std::filesystem::path root = std::filesystem::weakly_canonical(rootPath);
		const std::filesystem::path active = std::filesystem::weakly_canonical(aPath);

		const std::filesystem::path rel = active.lexically_relative(root);

		if (rel.empty() || *rel.begin() == "..")
		{
			activePath = rootPath;
			return;
		}

		activePath = aPath;
	}

	void AssetBrowserViewContextMenu::SetRootPath(const std::filesystem::path& aPath)
	{
		rootPath = aPath;
	}

	void AssetBrowserViewContextMenu::UpdateAlways()
	{
		if (renameModal) {
			ImGui::OpenPopup("SetName");
		}

		if (ImGui::BeginPopupModal("SetName", &renameModal, ImGuiWindowFlags_AlwaysAutoResize))
		{
			if (focusNameRename) {
				focusNameRename = false;
				ImGui::SetKeyboardFocusHere();
			}

			ImGui::InputText("New name", tempName, 512);

			if (ImGui::Button("OK") || Input::Input::GetKeyDown(Keycode::ENTER))
			{
				const std::filesystem::path old_file = activePathAtRenaming;
				const std::filesystem::path old_meta = activePathAtRenaming.generic_string() + ".meta";

				const std::string extension = old_file.extension().generic_string();
				const std::string newName = tempName;

				const std::filesystem::path dir = activePathAtRenaming.parent_path();

				const std::filesystem::path new_file = dir / (newName + extension);
				const std::filesystem::path new_meta = dir / (newName + extension + ".meta");

				std::filesystem::rename(old_file, new_file);
				std::filesystem::rename(old_meta, new_meta);

				ImGui::CloseCurrentPopup();
				renameModal = false;
			}

			ImGui::SameLine();

			if (ImGui::Button("Cancel") || Input::Input::GetKeyDown(Keycode::ESCAPE))
			{
				ImGui::CloseCurrentPopup();
				renameModal = false;
			}

			ImGui::EndPopup();
		}
	}

	void AssetBrowserViewContextMenu::Update()
	{
		if (ImGui::BeginMenu("Create"))
		{
			CreateMenu();
			ImGui::EndMenu();
		}

		if (ImGui::MenuItem("Show in Explorer"))
		{
			std::wstring command = L"/select,\"" + activePath.wstring() + L"\"";

			ShellExecuteW(
				nullptr,
				L"open",
				L"explorer.exe",
				command.c_str(),
				nullptr,
				SW_SHOWNORMAL
			);
		}

		if (activePath.empty()) ImGui::BeginDisabled();

		if (ImGui::MenuItem("Rename"))
		{
			activePathAtRenaming = activePath;
			std::string str = activePathAtRenaming.filename().replace_extension().string();
			memcpy(tempName, str.c_str(), str.size() + 1);

			renameModal = true;
			focusNameRename = true;
		}

		if (ImGui::MenuItem("Open"))
		{
			ShellExecute(NULL, "open", activePath.string().c_str(), NULL, NULL, 10);
		}

		if (ImGui::MenuItem("Delete"))
		{
			std::filesystem::remove(activePath);
		}

		if (activePath.empty()) ImGui::EndDisabled();

		if (ImGui::MenuItem("Copy Path"))
		{
			//LOG_ERROR("Copy Path not implemented.");
		}

		if (ImGui::MenuItem("Recompile"))
		{
			GameModuleManager::Reload();
		}
	}

	void AssetBrowserViewContextMenu::CreateMenu()
	{
		if (ImGui::MenuItem("Folder"))
		{
			std::filesystem::path savedPath;
			if (activePath.has_extension())
			{
				activePath.remove_filename();
				savedPath = activePath;
			}
			else
				savedPath = activePath;

			std::filesystem::create_directory(PathManager::GetAssetsPath() / activePath / "NewFolder");

			activePath = savedPath;
		}

		if (ImGui::MenuItem("Material"))
		{
			std::filesystem::path folder = activePath;

			std::filesystem::path newFile = folder / "Material.mat";
			for (int i = 1; std::filesystem::exists(newFile); ++i)
				newFile = folder / ("Material " + std::to_string(i) + ".mat");

			std::error_code ec;
			std::filesystem::copy_file(PathManager::GetEngineAssetsPath() / "Default/Materials/Default_2D_Material.mat", newFile, ec);

			if (!ec)
			{
				activePathAtRenaming = newFile;
				std::string str = activePathAtRenaming.filename().replace_extension().string();
				memcpy(tempName, str.c_str(), str.size() + 1);

				renameModal = true;
				focusNameRename = true;
			}
		}

		if (ImGui::MenuItem("Component"))
		{

		}

		if (ImGui::MenuItem("Scene"))
		{
			std::filesystem::path folder = activePath;

			std::filesystem::path newFile = folder / "NewScene.scene";
			for (int i = 1; std::filesystem::exists(newFile); ++i)
				newFile = folder / ("NewScene " + std::to_string(i) + ".scene");

			std::ofstream file(newFile);
			file.close();

			if (std::filesystem::exists(newFile))
			{
				activePathAtRenaming = newFile;
				std::string str = activePathAtRenaming.filename().replace_extension().string();
				memcpy(tempName, str.c_str(), str.size() + 1);

				renameModal = true;
				focusNameRename = true;
			}
		}
	}
}
#endif