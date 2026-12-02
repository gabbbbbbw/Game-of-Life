#include <SFML/Graphics.hpp>
#include <optional>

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

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        window.clear(sf::Color(15, 18, 25));

        for (int row{ 0 }; row < gridRows; ++row)
        {
            for (int column{ 0 }; column < gridColumns; ++column)
            {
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