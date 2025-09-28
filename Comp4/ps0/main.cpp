#include <SFML/Graphics.hpp>

int main()
{
    // Create the main window
    sf::RenderWindow window(sf::VideoMode(850, 850), "SFML window");

    // Load a sprite to display
    sf::Texture texture;
    if (!texture.loadFromFile("sprite.png"))
        return EXIT_FAILURE;

    sf::Sprite sprite(texture);
    sprite.setScale(0.5f, 0.5f);
    sprite.setPosition(375.f, 375.f);


    // Start the game loop
    while (window.isOpen())
    {
        // Process events
        sf::Event event;
        while (window.pollEvent(event))
        {
            // Close window: exit
            if (event.type == sf::Event::Closed)
                window.close();
        }
        sf::Vector2f move(0.f, 0.f);
     
  // Respond to keystrokes to move the sprite
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))    sprite.move(0, -5);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))  sprite.move(0, 5);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))  sprite.move(-5, 0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) sprite.move(5, 0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
            sprite.rotate(5); 
    sprite.move(move);

        // Clear screen
        window.clear();
        // Draw the sprite
        window.draw(sprite);
        // Update the window
        window.display();
    }

    return EXIT_SUCCESS;
}
