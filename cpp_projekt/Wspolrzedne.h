#pragma once

struct Wspolrzedne
{
	unsigned int x;
	unsigned int y;

	// Do std::sortowania, porównywania
	bool operator<(const Wspolrzedne& inne) const
	{
		if (x != inne.x)
			return x < inne.x;
		return y < inne.y;
	}

	bool operator==(const Wspolrzedne& inne) const
	{
		return x == inne.x && y == inne.y;
	}

	bool operator!=(const Wspolrzedne& inne) const
	{
		return x != inne.x || y != inne.y;
	}
};
