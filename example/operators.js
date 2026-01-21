export const Easing = {
  Quadratic: {
    In: function(amount) { return amount * amount; },
    Out: function(amount) { return amount * (2 - amount); },
    InOut: function(amount) {
      if ((amount *= 2) < 1) {
        return 0.5 * amount * amount;
      }
      return -0.5 * (--amount * (amount - 2) - 1);
    },
  },
  Cubic: {
    Out: function(amount) { return --amount * amount * amount + 1; },
    InOut: function(amount) {
      if ((amount *= 2) < 1) {
        return 0.5 * amount * amount * amount;
      }
      return 0.5 * ((amount -= 2) * amount * amount + 2);
    },
  },
};

export function testOperators() {
  let x = 10;
  let y = 1 - --x;
  let z = y + +x;
  return y;
}
