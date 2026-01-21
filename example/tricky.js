export function trickyCases() {
  // Test return with no semicolon
  if (true) {
    return
    x;
  }

  // Test a + +b pattern
  let x = a + +b;
  let y = a - -b;

  // Test regex vs division
  let div = 10 / 2;
  let regex = /test/gi;
  let regex2 = /[a-z]+/;

  // Test template literals
  let template = `hello ${name} world`;

  // Test string with comments inside
  let str = "this is // not a comment";
  let str2 = 'this is /* also not */ a comment';

  /* block comment
     spanning lines
  */
  return template;
}
