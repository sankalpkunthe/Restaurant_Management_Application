async function loadMenu() {
    try {
        const response = await fetch("data/menu.json");
        const menuItems = await response.json();
        const container = document.getElementById("menuContainer");

        menuItems.forEach(item => {
            const card = document.createElement("div");
            card.classList.add("menu-card");
            card.innerHTML = `<h2>${item.name}</h2>
                            <p class="category">Category: ${item.category}</p>
                            <p class="price">Price: ₹${item.price}</p>
                            <p>Stock: ${item.quantity}</p>`;
            container.appendChild(card);
        });
    }
    catch(error) {
        console.error(error);
    }
}

loadMenu();