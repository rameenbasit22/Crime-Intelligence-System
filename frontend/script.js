const data = window.dashboardData;

if (!data) {
    document.getElementById("caseList").textContent =
        "Dashboard data not found. Run the C++ program first.";
} else {
    document.getElementById("totalCases").textContent = data.totalCases;
    document.getElementById("activeCases").textContent = data.activeCases;
    document.getElementById("totalSuspects").textContent = data.totalSuspects;
    document.getElementById("totalEvidence").textContent = data.totalEvidence;

    const caseList = document.getElementById("caseList");
    caseList.innerHTML = "";

    data.cases.forEach(item => {
        const p = document.createElement("p");
        p.textContent = `Case ${item.id} - ${item.type} - ${item.location} - ${item.date}`;
        caseList.appendChild(p);
    });

    const suspectList = document.getElementById("suspectList");
    suspectList.innerHTML = "";

    data.suspects.forEach(item => {
        const p = document.createElement("p");
        p.textContent = `Suspect ${item.id} - ${item.name} - Age: ${item.age}`;
        suspectList.appendChild(p);
    });

    const evidenceList = document.getElementById("evidenceList");
    evidenceList.innerHTML = "";

    data.evidence.forEach(item => {
        const p = document.createElement("p");
        p.textContent = `Evidence ${item.id} - ${item.type} - Case ID: ${item.caseId}`;
        evidenceList.appendChild(p);
    });

    const relationshipList = document.getElementById("relationshipList");
    relationshipList.innerHTML = "";

    data.relationships.forEach(item => {
        const p = document.createElement("p");

        const types = {
            1: "Suspect",
            2: "Case",
            3: "Evidence"
        };

        p.textContent =
            `${types[item.type1]} ${item.id1} → ${types[item.type2]} ${item.id2}`;

        relationshipList.appendChild(p);
    });

    if (data.cases.length === 0) {
        caseList.textContent = "No active cases found.";
    }

    if (data.suspects.length === 0) {
        suspectList.textContent = "No active suspects found.";
    }

    if (data.evidence.length === 0) {
        evidenceList.textContent = "No active evidence found.";
    }

    if (data.relationships.length === 0) {
        relationshipList.textContent = "No relationships found.";
    }
}