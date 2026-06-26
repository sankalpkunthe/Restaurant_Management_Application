async function loadDashboard() {
    try {
        const response = await fetch("data/report.json");
        const data = await response.json();

        document.getElementById("revenue").textContent = "₹" + data.totalRevenue;
        document.getElementById("orders").textContent = data.totalOrders;
        document.getElementById("reservations").textContent = data.totalReservations;
    }
    catch(error) {
        console.error(error);
    }
}

loadDashboard();