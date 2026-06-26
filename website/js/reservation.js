async function loadReservations() {
    try {
        const response = await fetch("data/reservations.json");
        const reservations = await response.json();
        const tbody = document.querySelector("#reservationTable tbody");

        reservations.forEach( reservation => {
                const row = document.createElement("tr");
                row.innerHTML =`<td>${reservation.id}</td>
                                <td>${reservation.name}</td>
                                <td>${reservation.phone}</td>
                                <td>${reservation.table}</td>
                                <td>${reservation.date}</td>
                                <td>${reservation.time}</td>`;
                tbody.appendChild(row);
            }
        );
    }
    catch(error) {
        console.error(error);
    }
}

loadReservations();