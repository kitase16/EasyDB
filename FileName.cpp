#include <iostream>
#include <string>
#include <vector>
#include <cstdint>

struct EasyDB {
	std::intmax_t Width = -1;
	std::intmax_t Height = -1;
	std::vector<std::vector<std::string>> data;
	enum Command{None,Set,Get,Resize,Show};
};

struct Command {
	EasyDB::Command Command =EasyDB::None;
	std::intmax_t X=-1;
	std::intmax_t Y=-1;
	std::string Value="-1@None.";
};

Command Query(std::string& Input) {
	Command cmd;

	if (Input.find("Set")!=Input.npos) {cmd.Command = EasyDB::Set;}
	if (Input.find("Get")!=Input.npos) {cmd.Command = EasyDB::Get;}
	if (Input.find("Resize")!=Input.npos) {cmd.Command = EasyDB::Resize;}
	if (Input.find("Show")!=Input.npos) {cmd.Command = EasyDB::Show;}
	std::size_t X = Input.find_first_of("X=");
	std::size_t Y = Input.find_first_of("Y=");

	if (X != Input.npos) {
		std::size_t End = Input.find_first_of(" ",X);
		cmd.X = std::stoll(Input.substr(X+2,End-X-2));
	}
	if (Y != Input.npos) {
		std::size_t End = Input.find_first_of(" ",Y);
		cmd.Y = std::stoll(Input.substr(Y+2,End-Y-2));
	}

	std::size_t Z = Input.find_first_of("Value=");
	
	if (Z != Input.npos) {
		std::size_t End = Input.find_first_of("\n",Z);
		cmd.Value = Input.substr(Z+6,End-Z-6);
	}
	
	return cmd;
}

bool Execute(EasyDB& DB, Command& cmd) {
	switch (cmd.Command) {
		case EasyDB::Set:
			if (cmd.X < DB.Width && cmd.Y < DB.Height) {
				DB.data[cmd.Y][cmd.X] = cmd.Value;
				return true;
			}
			return false;
		case EasyDB::Get:
			if (cmd.X < DB.Width && cmd.Y < DB.Height) {
				std::cout << DB.data[cmd.Y][cmd.X] << std::endl;
				return true;
			}
			return false;
		case EasyDB::Resize:
			DB.Width = cmd.X;
			DB.Height = cmd.Y;
			DB.data.resize(DB.Height);
			for (auto& row : DB.data) {
				row.resize(DB.Width);
			}
			return true;
		case EasyDB::Show:
			for (const auto& row : DB.data) {
				for (const auto& cell : row) {
					std::cout << cell << " ";
				}
				std::cout << std::endl;
			}
			return true;
		default:
			return false;
	}
}

int main() {
	EasyDB DB;
	std::string Input;
	while (std::getline(std::cin,Input)) {
		Command cmd = Query(Input);
		if (!Execute(DB,cmd)) {
			std::cout << "Invalid Command." << std::endl;
		}
	}
	return 0;
}