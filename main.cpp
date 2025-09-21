#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <ranges>
#include <algorithm>
#include <limits>
#include <cstddef>

const std::string operators{ "^*/+-" };

int main()
{
	std::cout << "* int is the type used in this calculator\n\n";

	try
	{
		std::vector<std::string> equationComponents;
		
		while (true)
		{
			std::string input;

			std::cout << "Number> ";
			std::getline(std::cin, input);
			[[maybe_unused]] const int temp = std::stoi(input);
			equationComponents.push_back(input);

			std::cout << "Operator> ";
			std::getline(std::cin, input);
			if (input.empty())
				break;
			else if ((input.size() != 1) || !std::ranges::contains(operators, input[0]))
				throw std::invalid_argument{ "Math operators: ^, *, /, +, -" };
			equationComponents.push_back(input);
		}

		const std::vector<std::string> originalEquationComponents{ equationComponents };

		while (equationComponents.size() > 1)
		{
			if (const auto powIter = std::find_if(equationComponents.begin(), equationComponents.end(),
				[](std::string_view str) {return str == "^"; });
				powIter != equationComponents.end())
			{
				const int
					lArg = std::stoi(*(powIter - 1)),
					rArg = std::stoi(*(powIter + 1));

				int res = rArg >= 0;

				for (int i = 0; i < rArg; ++i)
				{
					if ((res > 0) && (lArg > 0))
					{
						if (!(res <= std::numeric_limits<int>::max() / lArg))
							throw std::runtime_error{ "Output will overflow" };
					}
					else if ((res > 0) && (lArg < 0))
					{
						if (!(res >= std::numeric_limits<int>::lowest() / lArg))
							throw std::runtime_error{ "Output will underflow" };
					}
					else if ((res < 0) && (lArg > 0))
					{
						if (!(res >= std::numeric_limits<int>::lowest() / lArg))
							throw std::runtime_error{ "Output will underflow" };
					}
					else if ((res < 0) && (lArg < 0))
					{
						if (!(res <= std::numeric_limits<int>::max() / lArg))
							throw std::runtime_error{ "Output will overflow" };
					}

					res *= lArg;
				}

				std::vector<std::string> temp(equationComponents.begin(), powIter - 1);
				temp.emplace_back(std::to_string(res));
				temp.insert(temp.end(), powIter + 2, equationComponents.end());

				equationComponents = std::move(temp);
				continue;
			}

			const auto multIter = std::find_if(equationComponents.begin(), equationComponents.end(),
				[](std::string_view str) {return str == "*"; });
			const auto divIter = std::find_if(equationComponents.begin(), equationComponents.end(),
				[](std::string_view str) {return str == "/"; });

			if ((multIter != equationComponents.end())
				&& ((divIter == equationComponents.end()) || (multIter < divIter)))
			{
				const int
					lArg = std::stoi(*(multIter - 1)),
					rArg = std::stoi(*(multIter + 1));

				if ((lArg > 0) && (rArg > 0))
				{
					if (!(lArg <= std::numeric_limits<int>::max() / rArg))
						throw std::runtime_error{ "Output will overflow" };
				}
				else if ((lArg > 0) && (rArg < 0))
				{
					if (!(lArg >= std::numeric_limits<int>::lowest() / rArg))
						throw std::runtime_error{ "Output will underflow" };
				}
				else if ((lArg < 0) && (rArg > 0))
				{
					if (!(lArg >= std::numeric_limits<int>::lowest() / rArg))
						throw std::runtime_error{ "Output will underflow" };
				}
				else if ((lArg < 0) && (rArg < 0))
				{
					if (!(lArg <= std::numeric_limits<int>::max() / rArg))
						throw std::runtime_error{ "Output will overflow" };
				}

				const int res = lArg * rArg;

				std::vector<std::string> temp(equationComponents.begin(), multIter - 1);
				temp.emplace_back(std::to_string(res));
				temp.insert(temp.end(), multIter + 2, equationComponents.end());

				equationComponents = std::move(temp);
				continue;
			}

			if ((divIter != equationComponents.end())
				&& ((multIter == equationComponents.end()) || (divIter < multIter)))
			{
				const int
					lArg = std::stoi(*(divIter - 1)),
					rArg = std::stoi(*(divIter + 1));

				if (rArg == 0)
					throw std::runtime_error{ "Output will overflow" };

				const int res = lArg / rArg;

				std::vector<std::string> temp(equationComponents.begin(), divIter - 1);
				temp.emplace_back(std::to_string(res));
				temp.insert(temp.end(), divIter + 2, equationComponents.end());

				equationComponents = std::move(temp);
				continue;
			}

			const auto addIter = std::find_if(equationComponents.begin(), equationComponents.end(),
				[](std::string_view str) {return str == "+"; });
			const auto subIter = std::find_if(equationComponents.begin(), equationComponents.end(),
				[](std::string_view str) {return str == "-"; });

			if ((addIter != equationComponents.end())
				&& ((subIter == equationComponents.end()) || (addIter < subIter)))
			{
				const int
					lArg = std::stoi(*(addIter - 1)),
					rArg = std::stoi(*(addIter + 1));

				if ((lArg > 0) && (rArg < 0))
				{
					if (!(lArg <= std::numeric_limits<int>::max() + rArg))
						throw std::runtime_error{ "Output will overflow" };
				}
				else if ((lArg < 0) && (rArg > 0))
				{
					if (!(lArg >= std::numeric_limits<int>::lowest() + rArg))
						throw std::runtime_error{ "Output will underflow" };
				}

				const int res = lArg + rArg;

				std::vector<std::string> temp(equationComponents.begin(), addIter - 1);
				temp.emplace_back(std::to_string(res));
				temp.insert(temp.end(), addIter + 2, equationComponents.end());

				equationComponents = std::move(temp);
				continue;
			}

			if ((subIter != equationComponents.end())
				&& ((addIter == equationComponents.end()) || (subIter < addIter)))
			{
				const int
					lArg = std::stoi(*(subIter - 1)),
					rArg = std::stoi(*(subIter + 1));

				if ((lArg < 0) && (rArg > 0))
				{
					if (!(lArg >= std::numeric_limits<int>::lowest() + rArg))
						throw std::runtime_error{ "Output will underflow" };
				}
				else if ((lArg > 0) && (rArg < 0))
				{
					if (!(lArg <= std::numeric_limits<int>::max() + rArg))
						throw std::runtime_error{ "Output will overflow" };
				}

				const int res = lArg - rArg;

				std::vector<std::string> temp(equationComponents.begin(), subIter - 1);
				temp.emplace_back(std::to_string(res));
				temp.insert(temp.end(), subIter + 2, equationComponents.end());

				equationComponents = std::move(temp);
				continue;
			}
		}

		std::cout << '\n';
		for (const std::string& component : originalEquationComponents)
			std::cout << component << ' ';
		if (!equationComponents.empty())
			std::cout << "= " << equationComponents.front() << '\n';
	}
	catch (const std::exception& e)
	{
		std::cout << "\nError> " << e.what() << '\n';
		return 1;
	}

	return 0;
}