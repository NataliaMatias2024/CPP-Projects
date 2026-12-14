/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:17:08 by namatias          #+#    #+#             */
/*   Updated: 2026/12/14 13:59:34 by namatias         ###   ########.fr       */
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

bool BitcoinExchange::checkFileOpen()
{
	this->_input.open(this->_fileName.c_str(), std::ios::in);
	if (!this->_input.is_open())
		return (false);
	return (true);
}

void BitcoinExchange::run()
{
	if (!checkFileOpen())
	{
		std::cerr << "Error: could not open file." << std::endl;
		return;
	}
}