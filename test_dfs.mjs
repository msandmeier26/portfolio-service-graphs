import createGraphServiceModule from './build-wasm/graph_service.js';

const Module = await createGraphServiceModule();

const request = {
    directed: true,
    vertices: ["A", "B", "C", "D", "E", "F", "G"],
    edges: [
        { from: "A", to: "D", weight: 1 },
        { from: "C", to: "E", weight: 1 },
        { from: "D", to: "A", weight: 1 },
        { from: "B", to: "C", weight: 1 },
        { from: "G", to: "B", weight: 1 },
        { from: "B", to: "E", weight: 1 },
        { from: "F", to: "G", weight: 1 },
        { from: "E", to: "D", weight: 1 },
        { from: "D", to: "E", weight: 1 },
        { from: "G", to: "A", weight: 1 }
    ],
    startVertex: "A"
};

const responseJson = Module.runDFS(JSON.stringify(request));
const response = JSON.parse(responseJson);
console.log(JSON.stringify(response, null, 2));
