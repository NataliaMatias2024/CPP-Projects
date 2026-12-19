/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:17:08 by namatias          #+#    #+#             */
/*   Updated: 2026/12/19 11:11:17 by namatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <cstdlib>
#include <cctype>
#include <sstream>
#include <iomanip>

BitcoinExchange::BitcoinExchange():_error(""), _fileName("") {}
BitcoinExchange::BitcoinExchange(const BitcoinExchange& obj)
	: _error(obj._error), _fileName(obj._fileName), _mapDb(obj._mapDb) {}
BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& obj)
{
	if (this != &obj)
	{
		if (this->_input.is_open())
			this->_input.close();
		this->_input.clear();
		this->_error = obj._error;
		this->_fileName = obj._fileName;
		this->_mapDb = obj._mapDb;
	}
	return (*this);
}

BitcoinExchange::~BitcoinExchange()
{
	if (this->_input.is_open())
		this->_input.close();
}

BitcoinExchange::BitcoinExchange(const std::string& file)
	: _error(""), _fileName(file) {}

int BitcoinExchange::run()
{
	if (!checkFileOpen())
	{
		std::cerr << "Error: could not open file." << std::endl;
		std::cerr << "Verify if the file exists and it's not the Data Base data.csv" << std::endl;
		return (1);
	}

	if (!loadDataBase())
	{
		std::cerr << _error << std::endl;
		return (1);
	}

	if (!processInput())
	{
		std::cerr << _error << std::endl;
		return (1);
	}

	return (0);
}

bool BitcoinExchange::checkFileOpen()
{
	if (this->_fileName == "data.csv")
		return (false);	
	this->_input.open(this->_fileName.c_str(), std::ios::in);
	if (!this->_input.is_open())
		return (false);
	return (true);
}

bool BitcoinExchange::failDb(int lineNumber)
{
	std::ostringstream	output;

	output << _error << " (data.csv line " << lineNumber << ")";
	_error = output.str();
	return (false);
}

bool BitcoinExchange::loadDataBase()
{
	std::ifstream	loadData("data.csv");
	std::string		line;
	int				lineNumber = 1;

	if (!loadData.is_open())
	{
		_error = "Error: could not open data.csv";
		return (false);
	}
	if (!std::getline(loadData,line))
	{
		_error = "Error: data.csv is empty";
		return (false);
	}
	else
	{
		if (line != "date,exchange_rate")
		{
			_error = "Error: invalid header in data.csv";
			failDb(1);
			return (false);
		}
	}
	

	while (std::getline(loadData,line))
	{
		lineNumber++;

		if (line.empty())
		{
			_error = "Error: bad input, empty line";
			failDb(lineNumber);
			return (false);
		}

		size_t position = line.find(',');
		if (position == std::string::npos)
		{
			_error = "Error: bad input, ',' is missing";
			failDb(lineNumber);
			return (false);
		}

		std::string date = line.substr(0, position);
		std::string value = line.substr(position + 1);
		
		if (!validDate(date) || !validValue(value))
		{
			failDb(lineNumber);
			return (false);
		}
		
		if (_mapDb.count(date) != 0)
		{
			_error = "Error: duplicated date => " + date;
			failDb(lineNumber);
			return (false);
		}
		_mapDb[date] = std::strtod(value.c_str(), NULL);
	}

	if (_mapDb.empty())
	{
		_error = "Error: data.csv has no valid data";
		return (false);
	}

	return (true);
}

bool	BitcoinExchange::validDate(const std::string& date)
{
	if (date.empty())
	{
		_error = "Error: bad input => date is missing";
		return (false);
	}

	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
	{
		_error = "Error: bad input => " + date;
		return (false);
	}

	std::string year  = date.substr(0, 4);
	std::string month = date.substr(5, 2);
	std::string day   = date.substr(8, 2);

	if(!isAllDigit(day) || !isAllDigit(month) || !isAllDigit(year))
	{
		_error = "Error: bad input => " + date;
		return (false);
	}

	int dayI = std::atoi(day.c_str());
	int	monthI = std::atoi(month.c_str());
	int yearI = std::atoi(year.c_str());

	if (!dateExists(dayI, monthI, yearI))
	{
		_error = "Error: bad input => " + date;
		return (false);
	}

	return (true);
}


bool	BitcoinExchange::isAllDigit(const std::string& str)
{
	if (str.empty())
		return (false);
	for (size_t i = 0; i < str.size(); i++)
	{
		if (!std::isdigit(static_cast<unsigned char>(str[i])))
			return (false);
	}
	return (true);
}

bool BitcoinExchange::dateExists(int day, int month, int year)
{
	if ((day < 1 || day > 31) || (month < 1 || month > 12))
		return (false);

	int calendar[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
		calendar[1] = 29;
	if (day > calendar[month - 1])
		return (false);
	return (true);
}

bool BitcoinExchange::validValue(const std::string& value)
{
	size_t i = 0;
	bool dot = false;
	bool digit = false;

	if (value.empty())
	{
		_error = "Error: bad input => value is missing";
		return (false);
	}

	if (value[0] == '-')
		i++;

	while (i < value.size())
	{
		if (value[i] == '.' && dot == false)
			dot = true;
		else if (std::isdigit(static_cast<unsigned char>(value[i])))
			digit = true;
		else
		{
			_error = "Error: bad input => " + value;
			return (false);
		}
		i++;
	}

	if (digit == false)
	{
		_error = "Error: bad input => " + value;
		return (false);
	}

	double limit = std::strtod(value.c_str(), NULL);
	if (limit < 0 )
	{
		_error = "Error: not a positive number.";
		return (false);
	}
	return (true);
}

bool BitcoinExchange::processInput()
{
	std::string		line;

	if (!std::getline(this->_input,line))
	{
		_error = "Error: the input file is empty";
		return (false);
	}
	else
	{
		if (line != "date | value")
		{
			_error = "Error: invalid header in file input";
			return (false);
		}
	}
	
	while (std::getline(this->_input,line))
	{

		if (line.empty())
		{
			std::cerr << "Error: bad input, empty line" << std::endl;
			continue ;
		}

		size_t position = line.find(" | ");
		if (position == std::string::npos)
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue ;
		}

		std::string date = line.substr(0, position);
		std::string value = line.substr(position + 3);
		if (!validDate(date) || !validValue(value))
		{
			std::cerr << _error << std::endl;
			continue ;
		}
		
		double valueInput = std::strtod(value.c_str(), NULL);
		if (valueInput > 1000)
		{
			std::cerr << "Error: too large a number." << std::endl;
			continue ;
		}
		
		exchange(date, valueInput);
	}
	return (true);
}

void BitcoinExchange::exchange(const std::string& date, double value)
{
	std::ostringstream	oss;
	oss << std::setprecision(15);

	std::map<std::string,double>::iterator	it;
	it = _mapDb.lower_bound(date);

	if (it != _mapDb.end() && it->first == date)
	{
		double result = it->second * value;
		oss << date << " => " << value << " = " << result;
	}
	else if (it == _mapDb.begin())
	{
		oss << "Error: no earlier date in database";
	}
	else
	{
		it--;
		double result = it->second * value;
		oss << date << " => " << value << " = " << result;
	}
	std::cout << oss.str() << std::endl;
}