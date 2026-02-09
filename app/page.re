let default = () => {
  <main className="container">
    <h1> {React.string("Next.js + Melange")}</h1>
    <p>
      {React.string("This page is authored in Reason and compiled by Melange.")}
    </p>
    <p>
      <Next.Link href="/about">
        {React.string("Open the about page")}
      </Next.Link>
    </p>
  </main>;
};
