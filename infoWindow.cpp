#include "infoWindow.h"

infoWindow::infoWindow() : x(0), y(0), brushSize(1), clearMap(false)
{
	this->opened = true;
	this->net = false;
	init();


}

void infoWindow::init() {

	std::thread t1(&infoWindow::update, this);
	t1.detach();
}
void infoWindow::update() {
	static int network = 0;
	int client = 0;
	window.create(sf::VideoMode(366, 400), "info window", sf::Style::None);
	this->window.setFramerateLimit(2);
	ImGui::SFML::Init(this->window);

	sf::Clock deltaClock;
	while (this->window.isOpen())
	{
		if (window.hasFocus()) {
			this->window.setFramerateLimit(30);
		}

		sf::Event event;
		while (this->window.pollEvent(event))
		{
			ImGui::SFML::ProcessEvent(this->window, event);

			if (event.type == sf::Event::Closed)
			{
				this->window.close();
				this->opened = false;
			}

		}
		ImGui::SFML::Update(window, deltaClock.restart());
		ImGui::SetNextWindowSize(ImVec2(366, 400));
		ImGui::SetNextWindowPos(ImVec2(0, 0));
		ImGui::Begin("Hello, world!", NULL, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoDecoration);

		sf::FloatRect sm(200, 200, 200, 200);
		int i = 1;
		ImGui::PushItemWidth(348);
		ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(color[0], color[1], color[2], 255));
		ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(color[0], color[1], color[2], 255));
		ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(color[0], color[1], color[2], 255));
		ImGui::SliderInt("##brush", &brushSize, 1, 25);
		ImGui::PopStyleColor(3);
		ImGui::Separator();

		ImGui::PushItemWidth(200);
		static int n = 5;
		ImGui::PushID(n);
		ImGui::ColorPicker3("##picker", this->color, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoSmallPreview | ImGuiColorEditFlags_DisplayHex);
		if (ImGui::BeginDragDropSource()) {
			ImGui::SetDragDropPayload(IMGUI_PAYLOAD_TYPE_COLOR_3F, this->color, sizeof(float) * 3);
			bool open_popup = ImGui::ColorButton("MyColor##3b", ImVec4(this->color[0], this->color[1], this->color[2], 255));

			ImGui::EndDragDropSource();
		}

		ImGui::PopID();
		ImGui::SameLine(0);
		ImGui::BeginGroup();
		static bool saved_palette_init = true;
		static ImVec4 saved_palette[30] = {};
		if (saved_palette_init)
		{
			for (int n = 0; n < IM_ARRAYSIZE(saved_palette); n++)
			{
				ImGui::ColorConvertHSVtoRGB(n / 31.0f, 0.8f, 0.8f,
					saved_palette[n].x, saved_palette[n].y, saved_palette[n].z);
				saved_palette[n].w = 1.0f; // Alpha
			}
			saved_palette_init = false;
		}
		static ImVec4 color;
		for (int n = 0; n < IM_ARRAYSIZE(saved_palette); n++)
		{
			ImGui::PushID(n);
			if ((n % 6) != 0)
				ImGui::SameLine(0.0f, ImGui::GetStyle().ItemSpacing.y);

			ImGuiColorEditFlags palette_button_flags = ImGuiColorEditFlags_NoAlpha | ImGuiColorEditFlags_NoPicker | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_None;
			if (ImGui::ColorButton("##palette", saved_palette[n], palette_button_flags, ImVec2(20, 20))) {
				this->color[0] = saved_palette[n].x;
				this->color[1] = saved_palette[n].y;
				this->color[2] = saved_palette[n].z;
			}

			// Allow user to drop colors into each palette entry. Note that ColorButton() is already a
			// drag source by default, unless specifying the ImGuiColorEditFlags_NoDragDrop flag.

			if (ImGui::BeginDragDropTarget())
			{
				if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(IMGUI_PAYLOAD_TYPE_COLOR_3F))
					memcpy((float*)&saved_palette[n], payload->Data, sizeof(float) * 3);
				ImGui::EndDragDropTarget();
			}

			ImGui::PopID();
		}
		ImGui::EndGroup();
		if (ImGui::Button("Clear")) {
			this->clearMap = true;
		}
		//		ImGui::NewLine();
		//		ImGui::InputText("Ip address", this->ip, sizeof(ip));
		ImGui::RadioButton("Network", &network, 1);
		if (network) {
			if (ImGui::Button("Server")) {
				this->net = true;
				netData[0] = "server";

			}
			//			ImGui::NewLine();
			if (ImGui::Button("Client")) {
				client = true;
			}
			if (client) {
				char buf[20];
				ImGui::InputText("Ip", buf, sizeof(buf));
				std::cout << buf << '\n';
				netData[0] = "client";
			}




		}





		ImGui::End();

		this->window.clear();

		ImGui::SFML::Render(this->window);
		this->window.display();



		if (this->closeWindow && window.isOpen()) {
			this->window.close();
			opened = false;

		}
		if (window.isOpen()) {
			window.setPosition(sf::Vector2i(x, y));
		}

	}
	ImGui::SFML::Shutdown();
}

void infoWindow::close() {
	this->closeWindow = true;
}

void infoWindow::setPosition(int a, int b) {
	x = a;
	y = b;
}
