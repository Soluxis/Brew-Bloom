# Project & Portfolio 1

### Tyler Hall

Hello my name is Tyler Hall. I am a student from Kansas City. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

## 📢Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

⚙️ Overview - What I worked on this past week
🌵 Challenges - What problems did I have & how I'm addressing them
🏆 Accomplishments - What is something I "leveled up" on this week
🔮 Next Steps - What I plan to prioritize and do next

### Week 1

### ⚙️ Overview

Planned the core gameplay mechanics for Brew & Bloom, established the initial class structure, and worked on implementing the main menu and reusable input validation.

### 🌵 Challenges

Determining how to create an engaging management simulator within the limitations of a console application. I addressed this by planning a station-based interface with separate screens for gardening, brewing, inventory, and customer orders.

### 🏆 Accomplishments

Improved my understanding of software architecture by separating application logic, rendering, and input handling into dedicated classes rather than relying on `main.cpp`.

### 🔮 Next Steps

Implement ingredient definitions, inventory management, and the gardening system, including planting, growth, and harvesting mechanics.

### Week 2

**⚙️ Overview**

This past week, I focused on implementing the foundational gameplay systems for Brew & Bloom. I created nine unique ingredients with varying rarities, growth times, harvest yields, and seed costs. I also implemented inventory management, shop station navigation, gardening, and centralized time management.

Players can now plant seeds, advance time, harvest mature crops, and collect ingredients in their inventory. This completes the first functional gameplay loop of the project.

**🌵 Challenges**

One of my biggest challenges this week was balancing gameplay mechanics while ensuring that multiple systems worked together without becoming overly dependent on one another. I addressed this by separating responsibilities between classes and creating a centralized time management function that updates plant growth whenever the player performs an action.

**🏆 Accomplishments**

My biggest area of improvement this week was writing scalable code with future functionality in mind. Rather than focusing solely on getting individual features working, I've been putting more thought into how each system will accommodate future mechanics and interact with other classes.

A great example of this is my centralized time management system. Although it currently only handles plant growth, it was designed to easily accommodate potion brewing, customer patience, and customer arrivals. By exercising more foresight during development, I've been able to reduce the need for future refactoring while keeping my code modular, reusable, and maintainable without unnecessarily overengineering it.

**🔮 Next Steps**

Before Week 3, I want to prioritize polishing the user input system to make gameplay more intuitive, efficient, and engaging. I'd like to explore arrow-key navigation, selectable menu options, and more interactive station interfaces rather than relying entirely on numbered inputs.

My goal is to make Brew & Bloom feel more like an actual game and less like a traditional console application. Once I'm satisfied with the user experience, I'll shift my focus toward potion brewing, customer orders, and the shop's economy.

### Week 3

**⚙️ Overview**

This week, I focused on improving the overall player experience and implementing the entire potion production system for Brew & Bloom. I started by refactoring the input system from traditional numbered menus to interactive keyboard navigation, allowing players to navigate menus, select garden plots, and preview items in real time. I then implemented potion recipes, individual potion inventory management, ingredient preparation, brewing progression, stirring, bottling, and quality calculations.

**📈 Improvements**

- Refactored the input system to support arrow keys and WASD through reusable menu and grid navigation systems.
- Redesigned the shop interface to utilize horizontal space more effectively, displaying station visuals alongside interactive menus.
- Implemented data-driven potion definitions and recipes with rarity-based brewing difficulty.
- Developed two reusable Quick Time Event (QTE) systems for ingredient preparation and potion stirring.
- Integrated brewing progression into the centralized time management system, allowing players to multitask between stations.
- Implemented potion quality calculations based on QTE performance, recipe accuracy, and brewing duration.
- Improved storage management, cauldron visuals, and overall quality of life.

**🌵 Challenges**

My biggest challenge this week was designing scalable and reusable systems rather than hardcoding functionality for each individual gameplay feature. With the number of interconnected systems continuing to grow, I needed to consider how my current implementation would accommodate future mechanics without requiring extensive refactoring.

I addressed this by separating responsibilities between classes and developing reusable systems for input handling, menu navigation, QTEs, and time progression. I also designed the brewing system with future equipment upgrades in mind, allowing automated ingredient preparation and stirring to eventually replace QTEs without requiring changes to the underlying quality calculation system.

**🏆 Accomplishments**

My biggest accomplishment this week was developing two fully functional, real-time QTE systems within a console application. I learned how to utilize non-blocking keyboard input, real-time clocks, and controlled animation loops to create interactive gameplay beyond traditional turn-based console inputs.

The directional QTE challenges players to complete randomized input sequences within a time limit, while the timing-based QTE requires players to stop a moving cursor within a target zone. Both systems feature scalable difficulty and performance-based scoring.

I'm particularly proud of how these systems transformed brewing from a passive, resource-management mechanic into an engaging, skill-based gameplay experience while remaining modular enough to support future mechanics and upgrades.

### Week 4

### **⚙️ Overview**

This week, I completed the remaining core gameplay systems for Brew & Bloom, including customer orders, reputation and shop progression, seed purchasing, daily progression, end-of-day reports, demand forecasting, shop upgrades, and save/load functionality.

### **🎨 Improvements**

I improved the console's readability by introducing purposeful color coding and action icons. I also refined the brewing experience by automating the transition from ingredient preparation to brewing, improving QTE feedback, and making demand forecasts more accessible.

### **🌵 Challenges**

The biggest challenge was integrating the remaining systems without disrupting existing functionality. Saving and loading was particularly challenging because it required preserving the state of multiple interconnected systems. I addressed this through modular class design, centralized data management, and validation.

### **🏆 Accomplishments**

I improved my understanding of file I/O, state management, and interconnected gameplay systems. I'm particularly proud of how reputation, demand forecasting, and purchasable automation upgrades work together to create a meaningful progression loop that rewards strategic planning.
