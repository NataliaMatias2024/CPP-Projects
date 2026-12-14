/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:17:08 by namatias          #+#    #+#             */
/*   Updated: 2026/12/14 12:21:16 by namatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(const std::string& file): _fileName(file) {}

BitcoinExchange::~BitcoinExchange()
{
	if (this->_input.is_open())
	{
		this->_input.close();
	}
}

bool BitcoinExchange::checkFileExist()
{
	this->_input.open(this->_fileName.c_str(), std::ios::in);
	if (!this->_input.is_open())
	{
		std::cerr << "File couldn't be opened. \n" <<  
			"Verify permissions and name of file!" << std::endl;
		return (false);
	}
	this->_input.close();
	return (true);
}

bool BitcoinExchange::checkNameFile()
{
	if (this->_fileName != "data.csv")
	{
		return (false);
	}
	return (true);
}

bool BitcoinExchange::checkExtension()
{
	if (this->_fileName.substr(this->_fileName.find_first_of(".") + 1) != "csv")
	{
		std::cerr << "Extension .csv is ok!!" << std::endl;
		return (false);
	}
	return (true);
}

void BitcoinExchange::run()
{
	if (!checkFileExist() || !checkNameFile() || !checkExtension())
	{
		std::cerr << "Erro: Wrong file! Your file need to be data.csv" << std::endl;
		return;
	}
		
}