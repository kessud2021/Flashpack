import { add, multiply } from "./math.js";
import * as utils from "./utils.js";

const result1 = add(5, 3);
const result2 = multiply(4, 2);

console.log("Add result:", result1);
console.log("Multiply result:", result2);
console.log("Greeting:", utils.greeting("Flashpack"));
