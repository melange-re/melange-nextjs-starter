import type { Metadata } from "next";
import "./globals.css";

export const metadata: Metadata = {
  title: "Melange + Next.js",
  description: "A Next.js app powered by Melange and Dune",
};

export default function RootLayout({
  children,
}: Readonly<{
  children: React.ReactNode;
}>) {
  return (
    <html lang="en">
      <body>{children}</body>
    </html>
  );
}
