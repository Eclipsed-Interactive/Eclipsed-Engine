#ifdef ECL_EDITOR

#include "GameObjectInspector.h"

#include "ImGui/ImGui.h"
#include <string>
#include <unordered_map>
#include"../InspectableTarget.h"

#include "ECS/ComponentManager.h"

#include "Reflection/Runtime/ReflectionRegistry.h"

#include "Editor/ImGui/ImGui_Impl.h"

#include "Editor/Views/Types/Inspector/InspectorFieldDrawer.h"
#include <Reflection/Attributes/Attributes.hpp>

namespace Eclipse::Editor
{
	ImGuiTextFilter GameObjectInspector::filter{};
	bool GameObjectInspector::compSearchIsFocused = false;

	void GameObjectInspector::Draw(const GameObjectTarget& target)
	{
		if (target.IsEmpty())
			return;

		if (ComponentManager::myEntityIdToEntity.find(target) == ComponentManager::myEntityIdToEntity.end())
			return;

		GameObject* gameObject = ComponentManager::myEntityIdToEntity.at(target);
		if (gameObject == nullptr) return;

		ImGuiStyle& style = ImGui::GetStyle();
		const ImVec2 padding = style.WindowPadding;

		{ // Enable
			bool enabled = gameObject->Enabled();

			ImGui::Checkbox("##game_object_enable", &enabled);

			if (ImGui::IsItemHovered())
			{
				ImGui::BeginTooltip();
				ImGui::Text("Enables the game object and stops it from updating.");
				ImGui::EndTooltip();
			}

			gameObject->Enable(enabled);
		}

		ImGui::SameLine();

		{
			char* name = GetNameBuffer(gameObject->GetID(), gameObject->GetName());
			if (ImGui::InputText("##gameobject_name", name, NAME_BUFFER_LENGTH, ImGuiInputTextFlags_EnterReturnsTrue))
			{
				gameObject->SetName(std::string(name));
			}

			if (ImGui::IsItemHovered())
			{
				ImGui::BeginTooltip();
				ImGui::Text("The name of the gameobject.");
				ImGui::EndTooltip();
			}
		}

		ImGui::SameLine();

		{ // static
			bool isStatic = gameObject->GetIsStatic();
			ImGui::Checkbox("static", &isStatic);

			if (ImGui::IsItemHovered())
			{
				ImGui::BeginTooltip();
				ImGui::Text("Sets the gameobject to be static.");
				ImGui::EndTooltip();
			}

			gameObject->SetIsStatic(isStatic);
		}

		ImGui::Spacing();
		ImGui::Separator();

		DrawComponents(gameObject->GetID());
	}

	void GameObjectInspector::DrawComponents(GameObjectID gobjId)
	{
		int counter = 0;

		Component* componentToRemove = nullptr;

		std::vector<Component*> comps = ComponentManager::GetComponents(gobjId);
		std::stable_sort(comps.begin(), comps.end(), [](const Component* a, const Component* b) {
			return a->GetUpdatePriority() > b->GetUpdatePriority();
			});

		for (auto comp : comps)
		{
			if (!comp)
				continue;

			ImGui::PushID(comp);

			const char* compName = comp->GetComponentName();

			ImGui_Impl::DrawComponentHeader(compName, comp->myInspectorWasDrawn);

			if (ImGui::BeginPopupContextItem("InspectorRightClickedComponent"))
			{
				if (ImGui::MenuItem("Remove"))
					componentToRemove = comp;

				ImGui::EndPopup();
			}

			if (!comp->myInspectorWasDrawn)
			{
				ImGui::PopID();
				continue;
			}


			ImGui::Indent(20.f);
			ImGui::Text("Is Replicated");
			ImGui::SameLine();
			ImGui::Checkbox("##is_replicated", &comp->IsReplicated);

			const Reflection::TypeEntry* type = Reflection::ReflectionRegistry::TryGetType(comp->GetComponentName());
			if (!type)
			{
				ImGui::TextDisabled("Not Reflected");
			}
			else
			{
				ImGui::PushID(comp);
				if (ImGui::BeginTable("##fields", 2, ImGuiTableFlags_Resizable))
				{
					ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoResize, 100);
					ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);

					for (const auto& fieldName : type->fieldOrder)
					{
						const Reflection::FieldEntry& field = type->fields.at(fieldName);
						if (field.attributeContainer.TryGet<Reflection::SameLine>() != nullptr)
							ImGui::SameLine();

						ImGui::PushID(fieldName.c_str());
						ImGui::TableNextRow();

						ImGui::TableNextColumn();
						ImGui::AlignTextToFramePadding();
						ImGui::TextUnformatted(fieldName.c_str()); // Format the name

						ImGui::TableNextColumn();
						ImGui::PushItemWidth(-FLT_MIN);
						InspectorFieldDrawer::Draw((void*)comp, field);
						ImGui::PopItemWidth();
						ImGui::PopID();
					}
					ImGui::EndTable();
				}

				ImGui::PopID();
			}

			ImGui::Unindent(20.f);

			ImGui::Dummy({ 0, 30 });
			ImGui::Separator();

			ImGui::PopID();
		}


		if (ImGui::BeginCombo("##ADD_COMPONENTS", "Add Component"))
		{
			if (!compSearchIsFocused)
			{
				ImGui::SetKeyboardFocusHere();
				filter = {};
				compSearchIsFocused = true;
			}

			filter.Draw("##Search");

			for (auto& [name, type] : Reflection::ReflectionRegistry::GetTypes())
			{
				if (type.flag != Reflection::ReflectionFlags::Component)
					continue;

				if (!filter.PassFilter(type.name.c_str())) continue;

				if (ImGui::Button(type.name.c_str(), ImVec2(-FLT_MIN, 0)))
				{
					ComponentManager::AddComponent(gobjId, type.createAtAddress, type.size);
					ImGui::CloseCurrentPopup();
					filter.Clear();
					compSearchIsFocused = false;
				}
			}

			//for (auto& [name, registeredComp] : ComponentRegistry::GetComponentTypeNameMap())
			//{
			//	if (!filter.PassFilter(name.c_str())) continue;

			//	if (ImGui::Button(name.c_str(), ImVec2(-FLT_MIN, 0)))
			//	{
			//		registeredComp.addComp(gobjId);
			//		ImGui::CloseCurrentPopup();
			//		filter = {};
			//		compSearchIsFocused = false;
			//	}
			//}

			ImGui::EndCombo();
		}
		else if (compSearchIsFocused)
		{
			filter = {};
			compSearchIsFocused = false;
		}

		if (componentToRemove)
		{
			ComponentManager::DeleteComponent(gobjId, 0, componentToRemove->GetComponentID());
		}
	}

	char* GameObjectInspector::GetNameBuffer(GameObjectID id, const std::string& initialName)
	{
		auto& nameBuffers = GetNameBuffers();
		auto [it, inserted] = nameBuffers.try_emplace(id);

		if (inserted)
		{
			strncpy(it->second.data(), initialName.c_str(), NAME_BUFFER_LENGTH - 1);
			it->second[NAME_BUFFER_LENGTH - 1] = '\0';
		}

		return it->second.data();
	}

	std::unordered_map<GameObjectID, std::array<char, NAME_BUFFER_LENGTH>, GUIDHash>& GameObjectInspector::GetNameBuffers()
	{
		static std::unordered_map<GameObjectID, std::array<char, NAME_BUFFER_LENGTH>, GUIDHash> nameBuffers;
		return nameBuffers;
	}
}

#endif