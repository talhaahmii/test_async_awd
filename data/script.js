function fetchData() {
  fetch('/data')
    .then(response => response.json())
    .then(data => {
      document.getElementById("box1").textContent = data.box1;
      document.getElementById("box2").textContent = data.box2;
      document.getElementById("box3").textContent = data.box3;
      document.getElementById("inputText").textContent = data.input;
    });
}

// Poll every 2 seconds
setInterval(fetchData, 2000);

document.getElementById("inputForm").addEventListener("submit", function(e) {
  e.preventDefault();
  const input = document.getElementById("inputField").value;
  fetch("/submit", {
    method: "POST",
    headers: { "Content-Type": "application/x-www-form-urlencoded" },
    body: `inputField=${encodeURIComponent(input)}`
  }).then(() => {
    document.getElementById("inputField").value = "";
  });
});
