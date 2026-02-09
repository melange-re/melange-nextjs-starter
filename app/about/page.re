let default = () => {
  <main className="container">
    <h1> {React.string("About")}</h1>
    <p>
      {React.string("This route is also compiled from Reason/Melange.")}
    </p>
    <p>
      <Next.Link href="/"> {React.string("Back home")} </Next.Link>
    </p>
  </main>;
};
