/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 18:50:52 by namatias          #+#    #+#             */
/*   Updated: 2026/12/19 00:07:28 by namatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"
#include <sstream>

RPN::RPN() {}
RPN::RPN(const RPN& obj) : _number(obj._number) {}
RPN& RPN::operator=(const RPN& obj)
{
	if (this != &obj)
		this->_number = obj._number;
	return (*this);
}
RPN::~RPN() {}

int RPN::run(const std::string& expression)
{
	std::istringstream iss(expression);
	std::string token;

	while (iss >> token)
	{
		if (token.size() != 1)
		{
			std::cerr << "Error: Invalid token" << std::endl;
			return (1);
		}

		char c = token[0];
		if (c >= '0' && c <= '9')
			this->_number.push(c - '0');
		else if (c == '+' || c == '-' || c == '/' || c == '*')
		{
			if (math(c))
				return (1);
		}
		else
		{
			std::cerr << "Error: Invalid character" << std::endl;
			return (1);
		}
	}
	
	if (this->_number.size() != 1)
	{
		std::cerr << "Error: Invalid expression" << std::endl;
		return (1);
	}
	std::cout << this->_number.top() << std::endl;
	this->_number.pop();
	return (0);
}

int RPN::math(const char c)
{
	if (this->_number.size() >= 2)
	{
		long right = this->_number.top();
		this->_number.pop();
		long left = this->_number.top();
		this->_number.pop();

		switch (c)
		{
			case '+':
				this->_number.push(left + right);
				return (0);
			case '-':
				this->_number.push(left - right);
				return (0);
			case '*':
				this->_number.push(left * right);
				return (0);
			case '/':
				if (right == 0)
				{
					std::cerr << "Error: Division by zero" << std::endl;
					return (1);
				}
				this->_number.push(left / right);
				return (0);
		}
	}
	else
	{
		std::cerr << "Error: Invalid expression" << std::endl;
		return (1);
	}
	return (0);
}