document.getElementById("totalCases").textContent = 3;
document.getElementById("activeCases").textContent = 2;
document.getElementById("totalSuspects").textContent = 3;
document.getElementById("totalEvidence").textContent = 3;

document.getElementById("caseList").innerHTML = `
    <p>Case 101 - Robbery - Active</p>
    <p>Case 102 - Theft - Active</p>
    <p>Case 103 - Fraud - Active</p>
`;

document.getElementById("suspectList").innerHTML = `
    <p>Suspect records will appear here.</p>
`;

document.getElementById("evidenceList").innerHTML = `
    <p>Evidence records will appear here.</p>
`;

document.getElementById("relationshipList").innerHTML = `
    <p>Relationship network information will appear here.</p>
`;