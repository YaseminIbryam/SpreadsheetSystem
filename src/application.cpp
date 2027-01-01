#include <iostream>
#include "table.h"
#include "textHelpers.h"
#include "commands.h"


int main()
{
	std::cout << "Spreadsheet\n";
	Table table;
	std::string line;
	while (std::getline(std::cin, line)) {
		std::string trimmedLine = std::string(trimView(std::string_view(line)));
		std::string upperTrimmedLine = upperStr(trimmedLine);
		if (upperTrimmedLine == "QUIT" || upperTrimmedLine == "EXIT") {
			break;
		}
		std::string out = execute(table, line);
		if(!out.empty()) {
			std::cout << out << std::endl;
		}
	}
}