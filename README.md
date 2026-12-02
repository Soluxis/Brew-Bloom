# Project Proposal & Planning

### 🏷️ Project Title

Brew & Bloom

### 💡 Project Idea

Brew & Bloom is a console-based potion shop management simulator. The player will manage a potion shop by growing and harvesting ingredients, brewing potions, and fulfilling customer orders. Players will need to balance their time, resources, and customer satisfaction while earning gold to purchase supplies and expand their shop.

### ⚙️ Core Features

- **Gardening System:** Plant, grow, and harvest ingredients used in potion recipes.
    
- **Potion Brewing:** Combine ingredients according to recipes to create different potions.
    
- **Customer Orders:** Receive and fulfill customer requests while managing their patience and satisfaction.
    
- **Inventory Management:** Track ingredients, seeds, supplies, and completed potions.
    
- **Time Management:** Advance in-game time through player actions, affecting plant growth, brewing progress, and customer patience.
    
- **Shop Progression:** Earn gold from sales and purchase supplies and shop upgrades.
    
- **Save/Load System:** Save and resume shop progress between gameplay sessions.
    

### 🧱 Class Plan

- `ShopManager` — Controls the main gameplay loop, time management, and shop progression.
    
- `Ingredient` — Stores ingredient properties, growth requirements, and value.
    
- `Garden` — Manages garden plots, planting, growth, and harvesting.
    
- `Inventory` — Tracks available ingredients, supplies, and completed potions.
    
- `Potion` — Stores potion recipes, quality, and sale value.
    
- `BrewingStation` — Handles ingredient combinations and brewing progress.
    
- `Customer` — Stores customer orders, patience, and satisfaction.
    
- `OrderManager` — Generates customer orders and handles order fulfillment.
    
- `ShopRenderer` — Handles console visuals, station interfaces, and information displays.
    
- `SaveManager` — Handles saving and loading game progress through file I/O.
    

### 🎯 Current Focus

My initial focus is establishing the project's class structure, creating the main menu and station navigation, and implementing the ingredient, inventory, and gardening systems. This will provide the foundation needed to develop potion brewing and customer interactions in later milestones.