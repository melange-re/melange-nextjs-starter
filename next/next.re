module Link = {
  /* https://nextjs.org/docs/api-reference/next/link#with-url-object *) (* */
  [@mel.module "next/link"] [@react.component]
  external make:
    (
      ~href: string,
      ~as_: string=?,
      ~prefetch: bool=?,
      ~replace: bool=?,
      ~scroll: bool=?,
      ~shallow: bool=?,
      ~passHref: bool=?,
      ~onClick: React.Event.Pointer.t => unit=?,
      ~onTouchStart: React.Event.Touch.t => unit=?,
      ~onMouseEnter: React.Event.Mouse.t => unit=?,
      ~children: React.element
    ) =>
    React.element =
    "default";
};

module Image = {
  /* https://nextjs.org/docs/app/api-reference/components/image */
  [@mel.module "next/image"] [@react.component]
  external make:
    (
      ~src: string,
      ~width: int, // px
      ~height: int, // px
      ~alt: string,
      ~loader: {
                 .
                 "src": string,
                 "width": int,
                 "quality": int,
               } =>
               string
                 =?,
      ~fill: bool=?,
      ~sizes: string=?,
      ~quality: int=?,
      ~priority: bool=?,
      ~placeholder: [ | `empty | `blur]=?,
      ~style: ReactDOM.Style.t=?,
      ~onLoadingComplete: Dom.element => unit=?,
      ~onLoad: Dom.element => unit=?,
      ~onError: React.Event.Image.t=?,
      ~loading: [@mel.string] [ | [@mel.as "lazy"] `lazy_ | `eager]=?,
      ~blurDataURL: string=?,
      ~className: string=?
    ) =>
    React.element =
    "default";
};

module Script = {
  /* https://nextjs.org/docs/app/api-reference/components/script */
  [@mel.module "next/script"] [@react.component]
  external make:
    (
      ~src: string,
      ~strategy: [
                   | `beforeInteractive
                   | `afterInteractive
                   | `lazyOnload
                   | `worker
                 ]
                   =?,
      ~onLoad: unit => unit=?,
      ~onReady: unit => unit=?,
      ~onError: Js.Exn.t => unit=?
    ) =>
    React.element =
    "default";
};

module Error = {
  [@mel.module "next/error"] [@react.component]
  external make:
    (~title: string=?, ~statusCode: int, ~children: React.element) =>
    React.element =
    "default";
};

module Head = {
  [@mel.module "next/head"] [@react.component]
  external make: (~children: React.element) => React.element = "default";
};

module Router = {
  type t;

  [@mel.send] external push: (t, string) => unit = "push";
  [@mel.send] external replace: (t, string) => unit = "replace";
  [@mel.send] external refresh: t => unit = "refresh";
  [@mel.send] external prefetch: (t, string) => unit = "prefetch";
  [@mel.send] external back: t => unit = "back";
  [@mel.send] external forward: t => unit = "forward";
};

[@mel.module "next/navigation"]
external useRouter: unit => Router.t = "useRouter";
[@mel.module "next/navigation"]
external useParams: unit => Js.Dict.t(string) = "useParams";
[@mel.module "next/navigation"]
external usePathname: unit => string = "usePathname";
[@mel.module "next/navigation"]
external useSearchParams: unit => Router.t = "useSearchParams";
[@mel.module "next/navigation"] [@mel.return nullable]
external useSelectedLayoutSegment: unit => option(string) =
  "useSelectedLayoutSegment";
[@mel.module "next/navigation"]
external useSelectedLayoutSegments: unit => list(string) =
  "useSelectedLayoutSegments";

[@mel.module "next/navigation"] external notFound: unit => 'a = "notFound";

module Navigation = {
  [@mel.module "next/navigation"]
  external redirect: (string, [ | `replace | `push]) => unit = "redirect";
  [@mel.module "next/navigation"]
  external permanentRedirect: (string, [ | `replace | `push]) => unit =
    "permanentRedirect";
};

type performanceEntry = {
  name: string,
  entryType: string,
  startTime: float,
  duration: float,
};

[@deriving jsConverter]
type rating = [
  | `good
  | [@mel.as "needs-improvement"] `needs_improvement
  | `poor
];

type metric = {
  id: string,
  name: string, // (TTFB, FCP, LCP, FID, CLS)
  delta: float,
  entries: Js.Array.array_like(performanceEntry),
  navigationType: [ | `navigate | `reload | `back_forward | `prerender],
  rating: string,
  value: float,
};

[@mel.module "next/web-vitals"]
external useReportWebVitals: (metric => unit) => unit = "useReportWebVitals";

module Config = {
  type t('a) = {publicRuntimeConfig: Js.t({..} as 'a)};

  [@mel.module "next/config"] external get: unit => t('a) = "default";
};

type dynamic = {ssr: bool};

[@mel.module "next/dynamic"]
external dynamic:
  (
    [@mel.uncurry] (unit => Js.Promise.t(React.component('props))),
    dynamic
  ) =>
  React.component('props) =
  "default";

external unsafeImport: string => Js.Promise.t('a) = "import";
