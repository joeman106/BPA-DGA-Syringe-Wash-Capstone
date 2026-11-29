CREATE TABLE "Components" (
  "cID" uuid primary key default gen_random_uuid(),
  "cName" varchar(255) NOT NULL,
  "cCategory" varchar(255) NOT NULL
    CHECK ("cCategory" IN ('sensors', 'wiring', 'controllers', 'pcbs', 'pumps-valves', 'machining', 'misc')),
  "cStatus" varchar(255) NOT NULL default 'planned',
  "cQuantity" int NOT NULL default 1
    CHECK ("cQuantity" > 0),
  "cEstUnitPriceCents" int
    CHECK ("cEstUnitPriceCents" > 0),
  "cActUnitPriceCents" int
    CHECK ("cActUnitPriceCents" > 0),
  "cDocURL" varchar(512) default '',

  CHECK (
    ("cStatus" = 'planned' AND "cEstUnitPriceCents" IS NOT NULL)
    OR
    ("cStatus" = 'actual' AND "cActUnitPriceCents" IS NOT NULL)
  )
);