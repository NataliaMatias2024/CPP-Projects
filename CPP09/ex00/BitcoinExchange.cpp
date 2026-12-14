/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:17:08 by namatias          #+#    #+#             */
/*   Updated: 2026/12/14 18:33:44 by namatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(const std::string& file): _fileName(file) {}

BitcoinExchange::~BitcoinExchange()
{
	if (this->_input.is_open())
		this->_input.close();
}

void BitcoinExchange::run()
{
	if (!checkFileOpen())
	{
		std::cerr << "Error: could not open file" << std::endl;
		return ;
	}

	if (!loadDataBase("data.csv"))
	{
		std::cerr << "Error: could not process the data base. Verify if the file is avaible" << std::endl;
		return ;
	}

}

bool BitcoinExchange::checkFileOpen()
{
	this->_input.open(this->_fileName.c_str(), std::ios::in);
	if (!this->_input.is_open())
		return (false);
	return (true);
}

bool BitcoinExchange::loadDataBase(const std::string& dataBase)
{
	std::map<const std::string, const std::string>::iterator index;
	std::ifstream	loadData("data.csv");
	std::string		line;

	while (std::getline(loadData,line))
	{

	}
}
