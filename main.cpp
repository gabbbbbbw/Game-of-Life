#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>

using Grid = std::vector<int>;

int cellindex(const int column, const int row, const int gridcolumns) {
    return row * gridcolumns + column;
}

bool insidegrid(const int column, const int row, const int gridcolumns, const int gridrows) {
    return column >= 0 && column < gridcolumns && row >= 0 && row < gridrows;
}

void paintcell(Grid& cells,
    const sf::Vector2i mouseposition,
    const float cellsize,
    const int gridcolumns,
    const int gridrows,
    const bool isalive)
{
    const int column = mouseposition.x / static_cast<int>(cellsize);

    const int row = mouseposition.y / static_cast<int>(cellsize);
    
    if (insidegrid(column, row, gridcolumns, gridrows)) {
        cells[cellindex(column, row, gridcolumns)] = isalive;
    }
}

int main()
{
    const unsigned int windowWidth{ 800u };
    const unsigned int windowHeight{ 800u };

    const float cellSize{ 20.f };

    const int gridColumns{ 40 };
    const int gridRows{ 40 };


    sf::RenderWindow window(
        sf::VideoMode({ windowWidth, windowHeight }),
        "Conway's Game of Life"
    );

    window.setFramerateLimit(60);

    sf::RectangleShape cell;
    cell.setSize({
        cellSize - 1.f,
        cellSize - 1.f
        });

    cell.setFillColor(sf::Color(40, 48, 60));
    Grid cells(gridColumns * gridRows, 0);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }
        const sf::Vector2i mouseposition =
            sf::Mouse::getPosition(window);

        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        {
            paintcell(
                cells,
                mouseposition,
                cellSize,
                gridColumns,
                gridRows,
                true
            );
        }

        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
        {
            paintcell(
                cells,
                mouseposition,
                cellSize,
                gridColumns,
                gridRows,
                false
            );
        }

        window.clear(sf::Color(15, 18, 25));

        for (int row{ 0 }; row < gridRows; ++row)
        {
            for (int column{ 0 }; column < gridColumns; ++column)
            {
                const int index =
                    cellindex(column, row, gridColumns);

                if (cells[index] == 1)
                {
                    cell.setFillColor(sf::Color::Green);
                }
                else
                {
                    cell.setFillColor(sf::Color(40, 48, 60));
                }

                cell.setPosition({
                    column * cellSize,
                    row * cellSize
                    });

                window.draw(cell);
            }
        }

        window.display();
        
    }
    return 0;
}